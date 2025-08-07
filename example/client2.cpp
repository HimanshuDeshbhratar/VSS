#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include "kuksa/val/v2/val.pb.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksaclient.h"

using namespace kuksa;

KuksaClient client;

void handleValueWithUnit(const std::string &signal, const kuksa::val::v2::Value &value) {
    std::string unit;
    try {
        unit = client.getUnitForSignal(signal);  // already a string
        if (!unit.empty()) {
            unit = " " + unit;
        }
    } catch (...) {
        unit = "";
    }

    std::cout << signal << ": ";
    switch (value.typed_value_case()) {
        case kuksa::val::v2::Value::kFloat: std::cout << value.float_(); break;
        case kuksa::val::v2::Value::kInt32: std::cout << value.int32(); break;
        case kuksa::val::v2::Value::kUint32: std::cout << value.uint32(); break;
        case kuksa::val::v2::Value::kBool: std::cout << (value.bool_() ? "true" : "false"); break;
        case kuksa::val::v2::Value::kString: std::cout << value.string(); break;
        default: std::cout << "[Unknown type]"; return;
    }
    std::cout << unit << std::endl;
}

void getSignalValue() {
    std::string signal;
    std::cout << "Enter signal to get: ";
    std::cin >> signal;

    kuksa::val::v2::Value val;
    if (client.getValue(signal, val)) {
        handleValueWithUnit(signal, val);
    } else {
        std::cout << "[get] Failed to get value.\n";
    }
}

void publishSignalValue() {
    std::string signal, type;
    std::cout << "Enter signal to publish to: ";
    std::cin >> signal;
    std::cout << "Enter type (float/int/uint32/bool/string): ";
    std::cin >> type;

    kuksa::val::v2::Value val;

    if (type == "float") {
        float v;
        std::cout << "Enter float value: ";
        std::cin >> v;
        val.set_float_(v);
    } else if (type == "int") {
        int32_t v;
        std::cout << "Enter int32 value: ";
        std::cin >> v;
        val.set_int32(v);
    } else if (type == "uint32") {
        uint32_t v;
        std::cout << "Enter uint32 value: ";
        std::cin >> v;
        val.set_uint32(v);
    } else if (type == "bool") {
        std::string input;
        std::cout << "Enter bool value (true/false): ";
        std::cin >> input;
        val.set_bool_(input == "true");
    } else if (type == "string") {
        std::string v;
        std::cin.ignore();
        std::cout << "Enter string value: ";
        std::getline(std::cin, v);
        val.set_string(v);
    } else {
        std::cout << "Unsupported type.\n";
        return;
    }

    client.publishValue(signal, val);
    std::cout << "[publish] Value published.\n";
}

void subscribeToSignal() {
    std::string signal;
    std::cout << "Enter signal to subscribe: ";
    std::cin >> signal;

    client.subscribe({signal}, [signal](const std::string &path, const kuksa::val::v2::Value &value) {
        std::cout << "[subscribe] ";
        handleValueWithUnit(path, value);
    });
}

int main() {
    if (!client.connect_v2("127.0.0.1:55555")) {
        std::cerr << "[Client2] Failed to connect.\n";
        return 1;
    }

    int choice;
    while (true) {
        std::cout << "\n=== Client 2 Menu ===\n";
        std::cout << "1. Get value\n2. Publish value\n3. Subscribe\n0. Exit\n> ";
        std::cin >> choice;

        switch (choice) {
            case 1: getSignalValue(); break;
            case 2: publishSignalValue(); break;
            case 3: subscribeToSignal(); break;
            case 0: return 0;
            default: std::cout << "Invalid option.\n";
        }
    }
}
