#include "FileManager.h"

#include <fstream>
#include <string>
#include <vector>

namespace {

bool parseSeatIds(const std::string& text, std::vector<std::string>& seatIds) {
    if (text.empty()) {
        return false;
    }

    std::size_t start = 0;
    while (true) {
        const std::size_t comma = text.find(',', start);
        const std::size_t end = (comma == std::string::npos) ? text.size() : comma;
        const std::string seatId = text.substr(start, end - start);
        if (seatId.empty()) {
            return false;
        }
        seatIds.push_back(seatId);

        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    return true;
}

bool hasInvalidFieldChars(const std::string& text) {
    return text.find_first_of("|\r\n") != std::string::npos;
}

bool parseRecord(const std::string& line, Booking& record) {
    std::vector<std::string> fields;
    fields.reserve(5);

    std::size_t start = 0;
    for (int i = 0; i < 4; ++i) {
        const std::size_t bar = line.find('|', start);
        if (bar == std::string::npos) {
            return false;
        }
        fields.push_back(line.substr(start, bar - start));
        start = bar + 1;
    }
    // There must be exactly five fields.
    if (line.find('|', start) != std::string::npos) {
        return false;
    }
    fields.push_back(line.substr(start));

    if (fields[0].empty()) {
        return false;
    }

    const std::string& status = fields[4];
    if (status != "ACTIVE" && status != "CANCELLED") {
        return false;
    }

    std::vector<std::string> seatIds;
    if (!parseSeatIds(fields[3], seatIds)) {
        return false;
    }

    record.bookingId = fields[0];
    record.customer.name = fields[1];
    record.customer.phone = fields[2];
    record.seatIds = seatIds;
    record.active = (status == "ACTIVE");
    return true;
}

}  // namespace

bool FileManager::saveData(const BookingSystem& system, const std::string& filename) {
    const std::vector<Booking> bookings = system.getAllBookings();

    // Reject fields that would break the line/field delimiters.
    for (const Booking& booking : bookings) {
        if (booking.bookingId.empty() ||
            booking.customer.name.empty() ||
            booking.seatIds.empty() ||
            hasInvalidFieldChars(booking.bookingId) ||
            hasInvalidFieldChars(booking.customer.name) ||
            hasInvalidFieldChars(booking.customer.phone)) {
            return false;
        }
    }

    std::ofstream output(filename.c_str(), std::ios::out | std::ios::trunc);
    if (!output) {
        return false;
    }

    for (const Booking& booking : bookings) {
        output << booking.bookingId << '|'
               << booking.customer.name << '|'
               << booking.customer.phone << '|';

        for (std::size_t i = 0; i < booking.seatIds.size(); ++i) {
            if (i != 0) {
                output << ',';
            }
            output << booking.seatIds[i];
        }

        output << '|' << (booking.active ? "ACTIVE" : "CANCELLED") << '\n';
    }

    output.flush();
    if (!output) {
        return false;
    }
    output.close();
    return !output.fail();
}

bool FileManager::loadData(BookingSystem& system, const std::string& filename) {
    std::ifstream input(filename.c_str(), std::ios::in);
    if (!input) {
        return false;
    }

    std::vector<Booking> records;
    std::string line;
    while (std::getline(input, line)) {
        // Accept both LF and CRLF files saved on Windows.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }

        Booking record{};
        if (!parseRecord(line, record)) {
            return false;
        }
        records.push_back(record);
    }

    if (input.bad()) {
        return false;
    }

    return system.restoreBookings(records);
}
