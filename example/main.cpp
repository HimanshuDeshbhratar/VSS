#include <ostream>
#include <stdio.h>
#include <unistd.h>

#include "kuksa/val/v2/val.pb.h"
#include "kuksaclient.h"
#include <kuksa/val/v2/types.pb.h>
#include <vector>

using namespace kuksa;

void handleValue(const kuksa::val::v2::Value &value) {
  switch (value.typed_value_case()) {
  case kuksa::val::v2::Value::kString:
    std::cout << "String value: " << value.string() << std::endl;
    break;
  case kuksa::val::v2::Value::kBool:
    std::cout << "Bool value: " << value.bool_() << std::endl;
    break;
  case kuksa::val::v2::Value::kInt32:
    std::cout << "Int32 value: " << value.int32() << std::endl;
    break;
  case kuksa::val::v2::Value::kUint32:
    std::cout << "Uint32 value: " << value.uint32() << std::endl;
    break;
  case kuksa::val::v2::Value::kFloat:
    std::cout << "Float value: " << value.float_() << std::endl;
    break;
  case kuksa::val::v2::Value::kDouble:
    std::cout << "Double value: " << value.double_() << std::endl;
    break;
  case kuksa::val::v2::Value::TYPED_VALUE_NOT_SET:
    break;
  default:
    std::cout << "Unsupported value type: " << value.typed_value_case()
              << std::endl;
    break;
  }
}

void on_data_reception_v2(const std::string &path,
                          const kuksa::val::v2::Value &value) {
  std::cout << "Subscription callback invoked on VSS point " << path
            << std::endl;
  handleValue(value);
}

int main() {
  KuksaClient instance;

  bool connectionStatus = instance.connect_v2("127.0.0.1:55555");
  printf("Connection to the server is  %s \n",
         (connectionStatus == true) ? "Successful" : "Failed");

  sleep(2);

  kuksa::val::v2::Value value{};
  // value.set_float_(69.01f);
  instance.publishValue("Vehicle.Speed", value);

  if (instance.getValue("Vehicle.Speed", value)) {
    handleValue(value);
  }

  kuksa::val::v2::Value value_1{};
  value_1.set_uint32(73);
  instance.publishValue("Vehicle.Chassis.Accelerator.PedalPosition", value_1);

  kuksa::val::v2::Value value_2{};
  value_2.set_bool_(false);
  instance.publishValue("Vehicle.IsMoving",value_2);

  if (instance.getValue("Vehicle.IsMoving", value_2)) {
    handleValue(value_2);
  }

  kuksa::val::v2::Value value_3{};
  // instance.publishValue("Vehicle.AverageSpeed",value_3);

  if (instance.getValue("Vehicle.AverageSpeed", value_3)) {
    handleValue(value_3);
  }

  kuksa::val::v2::Value value_4{};
  // instance.publishValue("Vehicle.Length",value_4);
  if (instance.getValue("Vehicle.Length", value_4)) {
    handleValue(value_4);
  }

  std::vector<kuksa::val::v2::Datapoint> datapoints;
  std::vector<std::string> signals_to_publish = {
      "Vehicle.Speed", "Vehicle.Chassis.Accelerator.PedalPosition", "Vehicle.AverageSpeed","Vehicle.Length"};

  datapoints = instance.getValues(signals_to_publish);

  if (!datapoints.empty()) {
    for (const auto &datapoint : datapoints) {
      handleValue(datapoint.value());
    }
  }

  sleep(1);

  std::vector<std::string> signals = {
      "Vehicle.Speed", "Vehicle.Powertrain.ElectricMotor.Temperature","Vehicle.AverageSpeed","Vehicle.Length"};
  instance.subscribe(signals, on_data_reception_v2);


  sleep(10);

  // TripMeterReading publish
  kuksa::val::v2::Value tripValue;
  tripValue.set_float_(123.45f);
  instance.publishValue("Vehicle.TripMeterReading", tripValue);
  std::cout << "Published Vehicle.TripMeterReading = 123.45" << std::endl;

  // Get TripMeterReading
  if (instance.getValue("Vehicle.TripMeterReading", value)) {
    std::cout << "Read Vehicle.TripMeterReading = ";
    handleValue(value);
  }

  sleep(5);
  return 0;
}






// #include <ostream>
// #include <stdio.h>
// #include <unistd.h>

// #include "kuksa/val/v2/val.pb.h"
// #include "kuksaclient.h"
// #include <kuksa/val/v2/types.pb.h>
// #include <vector>

// using namespace kuksa;

// int main() {
//     KuksaClient publisher;
//     if (!publisher.connect_v2("127.0.0.1:55555")) {
//         std::cerr << "[Publisher] Failed to connect to KUKSA DataBroker\n";
//         return 1;
//     }

//     kuksa::val::v2::Value value;
//     value.set_float_(88.8f);  // example value

//     publisher.publishValue("Vehicle.Speed", value);
//     std::cout << "[Publisher] Published Vehicle.Speed = 88.8\n";

//     return 0;
// }



