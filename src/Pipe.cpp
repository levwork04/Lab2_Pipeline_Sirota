#include "Pipe.h"
#include "InputUtils.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

int Pipe::nextId_ = 1;

namespace {

std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

}  // namespace

Pipe::Pipe(int id) : id_(id) {
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
}

void Pipe::readFromConsole() {
    if (id_ == 0) {
        id_ = nextId_++;
    }
    kilometerMark_ = InputUtils::readLine("Kilometer mark (name): ");
    lengthKm_ = InputUtils::readDouble("Length (km): ", 0.001, 100000.0);
    diameterMm_ = InputUtils::readDouble("Diameter (mm): ", 0.001, 10000.0);
    const int repairChoice = InputUtils::readInt("Under repair? (0 - no, 1 - yes): ", 0, 1);
    underRepair_ = (repairChoice == 1);
}

void Pipe::printToConsole() const {
    std::cout << "Pipe [id=" << id_ << "]\n"
              << "  Kilometer mark: " << kilometerMark_ << '\n'
              << "  Length: " << lengthKm_ << " km\n"
              << "  Diameter: " << diameterMm_ << " mm\n"
              << "  Under repair: " << (underRepair_ ? "yes" : "no") << '\n';
}

void Pipe::setUnderRepair(bool underRepair) {
    underRepair_ = underRepair;
}

bool Pipe::matchesName(const std::string& namePart) const {
    return toLowerCopy(kilometerMark_).find(toLowerCopy(namePart)) != std::string::npos;
}

bool Pipe::matchesRepairFlag(bool underRepair) const {
    return underRepair_ == underRepair;
}

void Pipe::saveToStream(std::ostream& out) const {
    out << "PIPE\n"
        << id_ << '\n'
        << kilometerMark_ << '\n'
        << lengthKm_ << '\n'
        << diameterMm_ << '\n'
        << (underRepair_ ? 1 : 0) << '\n';
}

bool Pipe::loadFromStream(std::istream& in) {
    std::string marker;
    if (!std::getline(in, marker) || marker != "PIPE") {
        return false;
    }
    int repairFlag = 0;
    if (!(in >> id_)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(in, kilometerMark_)) {
        return false;
    }
    if (!(in >> lengthKm_ >> diameterMm_ >> repairFlag)) {
        return false;
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (id_ <= 0 || lengthKm_ <= 0.0 || diameterMm_ <= 0.0 ||
        (repairFlag != 0 && repairFlag != 1)) {
        return false;
    }
    underRepair_ = (repairFlag == 1);
    if (id_ >= nextId_) {
        nextId_ = id_ + 1;
    }
    return true;
}
