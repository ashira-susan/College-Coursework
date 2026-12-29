// Interactive exit gate. Each field is asked again until it is valid.
#include <iostream>
#include <string>
#include "parking/ExitGate.hpp"
#include "parking/InputParser.hpp"

using namespace parking;

template <typename Parser>
static auto ask(const char* prompt, Parser parse) {
    std::string line;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::cout << line << '\n';  // echo, so piped runs are readable
        if (auto value = parse(line)) return *value;
        std::cout << "  invalid input, try again\n";
    }
    throw std::runtime_error("input ended");
}

int main() {
    try {
        Wallet wallet(ask("Wallet balance (Rs): ", input::parseAmount));
        const VehicleType type =
            ask("Vehicle (two-wheeler/car/bus): ", input::parseVehicle);
        const int hour = ask("Entry hour (0-23): ", input::parseHour);
        const int minute = ask("Entry minute (0-59): ", input::parseMinute);
        const int stay = ask("Minutes parked: ", input::parseDuration);

        const ExitGate gate(FeeCalculator::original());
        DailyLedger ledger;
        const ParkingSession session(type, hour * 60 + minute, stay);
        ExitResult r = gate.process(session, wallet, ledger);
        while (!r.allowed) {
            std::cout << "Fee " << r.fee.str() << ": recharge needed\n";
            wallet.topUp(ask("Recharge (Rs): ", input::parseAmount));
            r = gate.process(session, wallet, ledger);
        }
        std::cout << "Exit allowed. Fee " << r.fee.str() << ", balance "
                  << r.balanceAfter.str() << '\n';
    } catch (const std::exception& e) {
        std::cerr << "\nGate closed: " << e.what() << '\n';
        return 1;
    }
}
