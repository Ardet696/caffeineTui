#ifndef CAFFEINETUI_JSONINTAKEREPOSITORY_H
#define CAFFEINETUI_JSONINTAKEREPOSITORY_H

#include <string>
#include "business/repository/IIntakeRepository.h"


#ifndef CAFFEINETUI_DATA_DIR // cracked cmake
#define CAFFEINETUI_DATA_DIR "."
#endif

class JsonIntakeRepository : public IIntakeRepository
{
public:
    JsonIntakeRepository(std::string path = CAFFEINETUI_DATA_DIR "/intakes.json");

    std::vector<CaffeineIntake> loadAll() const override;
    void saveAll(const std::vector<CaffeineIntake>& intakes) override;

private:
    std::string path_;
};


#endif
