#ifndef CAFFEINETUI_IINTAKEREPOSITORY_H
#define CAFFEINETUI_IINTAKEREPOSITORY_H

#include <vector>
#include "business/model/CaffeineIntake.h"

class IIntakeRepository {
public:
    virtual ~IIntakeRepository() = default;

    virtual std::vector<CaffeineIntake> loadAll() const = 0;
    virtual void saveAll(const std::vector<CaffeineIntake>& intakes) = 0;
};

#endif
