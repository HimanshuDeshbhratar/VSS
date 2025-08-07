// #include <iostream>
// #include <unistd.h>
// #include <vector>
// #include <chrono>
// #include "kuksa/val/v2/val.pb.h"
// #include "kuksa/val/v2/types.pb.h"
// #include "kuksaclient.h"

// using namespace kuksa;

// std::chrono::steady_clock::time_point start_time;

// void handleValue(const kuksa::val::v2::Value &value) {
//     switch (value.typed_value_case()) {
//     case kuksa::val::v2::Value::kFloat:
//         std::cout << "Float value: " << value.float_() << std::endl;
//         break;
//     case kuksa::val::v2::Value::kBool:
//         std::cout << "Bool value: " << value.bool_() << std::endl;
//         break;
//     case kuksa::val::v2::Value::kString:
//         std::cout << "String value: " << value.string() << std::endl;
//         break;
//     default:
//         std::cout << "Unsupported type" << std::endl;
//     }
// }

// void on_data_reception(const std::string &path, const kuksa::val::v2::Value &value) {
//     auto now = std::chrono::steady_clock::now();

//     // Only show updates received after 1 second of subscription start
//     if (std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count() >= 1) {
//         std::cout << "[Subscriber] Update received for " << path << ": ";
//         handleValue(value);
//     } else {
//         std::cout << "[Subscriber] Ignored initial value\n";
//     }
// }

// int main() {
//     KuksaClient subscriber;
//     if (!subscriber.connect_v2("127.0.0.1:55555")) {
//         std::cerr << "[Subscriber] Failed to connect to KUKSA DataBroker\n";
//         return 1;
//     }

//     std::vector<std::string> signals = {"Vehicle.Speed"};
//     start_time = std::chrono::steady_clock::now();
//     subscriber.subscribe(signals, on_data_reception);
//     std::cout << "[Subscriber] Subscribed to Vehicle.Speed\n";

//     while (true) {
//         sleep(1);
//     }

//     return 0;
// }
