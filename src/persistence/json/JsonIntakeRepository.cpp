#include "JsonIntakeRepository.h"
#include "persistence/IntakeJsonMapper.h"

#include <fstream>
#include <sstream>

JsonIntakeRepository::JsonIntakeRepository(std::string path) : path_(std::move(path)) {}

std::vector<CaffeineIntake> JsonIntakeRepository::loadAll() const {
    std::ifstream file(path_);
    if (!file) return {};

    std::ostringstream buffer;
    buffer << file.rdbuf();
    return IntakeJsonMapper::fromJson(buffer.str());
}

void JsonIntakeRepository::saveAll(const std::vector<CaffeineIntake>& intakes) {
    std::ofstream file(path_, std::ios::trunc);
    if (!file) return;
    file << IntakeJsonMapper::toJson(intakes);
}
