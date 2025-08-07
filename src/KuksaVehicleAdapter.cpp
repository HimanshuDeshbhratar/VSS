#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include "KuksaVehicleAdapter.h"
#include <grpcpp/client_context.h>
#include <grpcpp/grpcpp.h>
#include <kuksa/val/v2/val.grpc.pb.h>
#include <memory>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
#include <vector>
#include <thread>

namespace kuksa {

const std::string loggerName = "KuksaVehicleAdapter";

class KuksaVehicleAdapter::KuksaVehicleAdapterImpl {
public:
  KuksaVehicleAdapterImpl() {
    spdlog::set_level(spdlog::level::debug);
    // mLogger = spdlog::stdout_color_mt(loggerName);

     if (!spdlog::get(loggerName)) {
      mLogger = spdlog::stdout_color_mt(loggerName); // update today code 
    } else {
      mLogger = spdlog::get(loggerName);
    }

    mIsRunning = false;
  }

  ~KuksaVehicleAdapterImpl() {
    if (mIsRunning.load()) {
      mIsRunning.store(false);
      mLogger->info("Stopping active subscription...");

      // Ensure the thread joins if necessary
      if (mSubscribeThread.joinable()) {
        mSubscribeThread.join();
      }
    }
  }; 

  //V2 APIs

  bool connect_v2(const std::string &server) {
    mLogger->info("Connect V2 called on {}", server);
    mChannel = grpc::CreateChannel(server, grpc::InsecureChannelCredentials());
    mStubV2 = kuksa::val::v2::VAL::NewStub(mChannel);

    auto deadline = std::chrono::system_clock::now() + std::chrono::seconds(2);
    auto connected = mChannel->WaitForConnected(deadline);

    if (!connected) {
      mLogger->debug("Failed to connect to server within deadline");
      return false;
    }

    return true;
  }

  bool getValue(const std::string &datapoint, kuksa::val::v2::Value &value) {
    mLogger->info("getValue invoked on {}", datapoint);

    if (!mStubV2) {
      return false;
    }

    grpc::ClientContext context;
    kuksa::val::v2::GetValueRequest request;
    kuksa::val::v2::GetValueResponse response;

    request.mutable_signal_id()->set_path(datapoint);

    const grpc::Status status = mStubV2->GetValue(&context, request, &response);

    if (!status.ok()) {
      mLogger->debug("RPC failed: {}", status.error_message());
      return false;
    }

    if (!response.has_data_point()) {
      mLogger->debug("Response has no data point");
      return false;
    }

    const auto &data_point = response.data_point();

    if (!data_point.has_value()) {
      mLogger->debug("Data point has no value");
      return false;
    }

    value = data_point.value();

    return true;
  }

  void subscribe(const std::vector<std::string> &datapoints,
                 kuksaCallbackV2 callback) {

    std::for_each(datapoints.begin(), datapoints.end(),
                  [this](const std::string &datapoint) {
                    mLogger->info("Starting subscription on {}", datapoint);
                  });

    if (mIsRunning) {
      mLogger->debug("Subscription already active");
    }

    auto ctx = std::make_unique<grpc::ClientContext>();
    kuksa::val::v2::SubscribeRequest request;

    for (const auto &datapoint : datapoints) {
      request.add_signal_paths(datapoint);
    }
    request.set_buffer_size(10);

    auto reader = mStubV2->Subscribe(ctx.get(), request);
    mIsRunning.store(true);

    mSubscribeThread =
        std::thread([this, reader = std::move(reader), ctx = std::move(ctx),
                     callback = std::move(callback)]() {
          kuksa::val::v2::SubscribeResponse response;

          while (mIsRunning.load()) {
            if (!reader->Read(&response)) {
              mLogger->debug("Stream disconnected");
              break;
            }

            for (const auto &entry : response.entries()) {
              const auto &path = entry.first;
              const auto &datapoint = entry.second;

              mLogger->debug("Received update for datapoint: {}", path);

              if (callback) {
                callback(path, datapoint.value());
              }
            }
          }
          auto status = reader->Finish();
        });

    mSubscribeThread.detach();
  }

  bool publishValue(const std::string &datapoint,
                    const kuksa::val::v2::Value &value) {
    mLogger->info("publishValue invoked on {}", datapoint);

    if (!mStubV2) {
      mLogger->debug("Client not connected");
      return false;
    }

    grpc::ClientContext context;
    kuksa::val::v2::PublishValueRequest request;
    kuksa::val::v2::PublishValueResponse response;

    request.mutable_signal_id()->set_path(datapoint);
    auto *data_point = request.mutable_data_point();
    *data_point->mutable_value() = value;


    auto now = std::chrono::system_clock::now();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch());
    auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch() - seconds);

    auto *timestamp = data_point->mutable_timestamp();
    timestamp->set_seconds(seconds.count());
    timestamp->set_nanos(nanos.count());

    const grpc::Status status =
        mStubV2->PublishValue(&context, request, &response);

    if (!status.ok()) {
      mLogger->debug("RPC failed: {}", status.error_message());
      return false;
    }

    return true;
  }



  std::string getUnitForSignal(const std::string &signalPath) {
    auto channel = grpc::CreateChannel("127.0.0.1:55555", grpc::InsecureChannelCredentials());
    std::unique_ptr<kuksa::val::v2::VAL::Stub> stub =
        kuksa::val::v2::VAL::NewStub(channel); 
    kuksa::val::v2::ListMetadataRequest request;
    request.set_root(signalPath); 

    kuksa::val::v2::ListMetadataResponse response;
    grpc::ClientContext context;

    grpc::Status status = stub->ListMetadata(&context, request, &response);

    if (!status.ok()) {
        spdlog::warn("[KuksaVehicleAdapter] ListMetadata RPC failed for {}: {}", 
                     signalPath, status.error_message());
        return "";
    }


    for (int i = 0; i < response.metadata_size(); ++i) {
    const auto &meta = response.metadata(i);
    if (!meta.unit().empty()) {
        return meta.unit();   // directly return unit
    }
}


    spdlog::info("[KuksaVehicleAdapter] No unit found for {}", signalPath);
    return "";
}

  // bool getServerInfo(kuksa::val::v2::GetServerInfoResponse &response) {
  //   mLogger->info("getServerInfo invoked");

  //   if (!mStubV2) {
  //     mLogger->debug("Client not connected");
  //     return false;
  //   }

  //   grpc::ClientContext context;
  //   kuksa::val::v2::GetServerInfoRequest request;

  //   const grpc::Status status =
  //       mStubV2->GetServerInfo(&context, request, &response);

  //   if (!status.ok()) {
  //     mLogger->debug("RPC failed: {}", status.error_message());
  //     return false;
  //   }

  //   return true;
  // }

  std::vector<kuksa::val::v2::Datapoint>
  getValues(const std::vector<std::string> &datapoints) {

    std::for_each(datapoints.begin(), datapoints.end(),
                  [this](const std::string &datapoint) {
                    mLogger->info("GetValues invoked on {}", datapoint);
                  });

    if (!mStubV2) {
      return {};
    }

    grpc::ClientContext context;
    kuksa::val::v2::GetValuesRequest request;
    kuksa::val::v2::GetValuesResponse response;

    for (const auto &datapoint : datapoints) {
      kuksa::val::v2::SignalID *signal_id = request.add_signal_ids();
      signal_id->set_path(datapoint);
    }

    const grpc::Status status =
        mStubV2->GetValues(&context, request, &response);

    if (status.ok()) {
      std::vector<kuksa::val::v2::Datapoint> datapoints;
      for (const auto &dp : response.data_points()) {
        datapoints.push_back(dp);
      }
      // happy path
      return datapoints;
    } else {
      mLogger->debug("RPC failed: {}", status.error_message());
      return {};
    }
  }

private:
  std::shared_ptr<grpc::Channel> mChannel;
  std::unique_ptr<kuksa::val::v1::VAL::Stub> mStubV1;
  std::unique_ptr<kuksa::val::v2::VAL::Stub> mStubV2;
  std::shared_ptr<spdlog::logger> mLogger;
  std::thread mSubscribeThread;
  std::atomic<bool> mIsRunning;
};

// Public interface implementations
KuksaVehicleAdapter::KuksaVehicleAdapter()
    : mKuksaVehicleAdapter(std::make_unique<KuksaVehicleAdapterImpl>()) {}

KuksaVehicleAdapter::~KuksaVehicleAdapter(){};

bool KuksaVehicleAdapter::connect_v2(const std::string &server) {
  return mKuksaVehicleAdapter->connect_v2(server);
}

bool KuksaVehicleAdapter::getValue(const std::string &datapoint,
                           kuksa::val::v2::Value &value) {
  return mKuksaVehicleAdapter->getValue(datapoint, value);
}

void KuksaVehicleAdapter::subscribe(const std::vector<std::string> &datapoints,
                            kuksaCallbackV2 callback) {
  return mKuksaVehicleAdapter->subscribe(datapoints, callback);
}

bool KuksaVehicleAdapter::publishValue(const std::string &datapoint,
                               const kuksa::val::v2::Value &value) {
  return mKuksaVehicleAdapter->publishValue(datapoint, value);
}

std::string KuksaVehicleAdapter::getUnitForSignal(const std::string &signalPath) {
    return mKuksaVehicleAdapter->getUnitForSignal(signalPath);
}

std::string KuksaVehicleAdapter::getDataTypeForSignal(const std::string &signalPath) {
    // Example: return "uint8" / "float" / "boolean"
    return "float"; // fallback
}



std::vector<kuksa::val::v2::Datapoint>
KuksaVehicleAdapter::getValues(const std::vector<std::string> &datapoints) {
  return mKuksaVehicleAdapter->getValues(datapoints);
}

}
