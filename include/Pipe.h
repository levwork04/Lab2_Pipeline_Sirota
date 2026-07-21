#pragma once

#include <iostream>
#include <string>

class Pipe {
public:
    Pipe() = default;
    explicit Pipe(int id);

    void readFromConsole();
    void printToConsole() const;
    void setUnderRepair(bool underRepair);

    int getId() const { return id_; }
    void setId(int id) { id_ = id; }

    const std::string& getKilometerMark() const { return kilometerMark_; }
    double getLength() const { return lengthKm_; }
    double getDiameter() const { return diameterMm_; }
    bool isUnderRepair() const { return underRepair_; }

    bool matchesName(const std::string& namePart) const;
    bool matchesRepairFlag(bool underRepair) const;

    void saveToStream(std::ostream& out) const;
    bool loadFromStream(std::istream& in);

    static int peekNextId() { return nextId_; }
    static void setNextId(int nextId) { nextId_ = nextId; }

private:
    static int nextId_;

    int id_ = 0;
    std::string kilometerMark_;
    double lengthKm_ = 0.0;
    double diameterMm_ = 0.0;
    bool underRepair_ = false;
};
