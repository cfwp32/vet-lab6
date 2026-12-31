#pragma once
#include "errors.h"
#include "in_memory_repo.h"
#include <string>
#include <vector>

class VetService {
public:
    explicit VetService(IAnimalRepository& repo) : repo_(repo) {}

    std::vector<const Animal*> catalogue() const {
        return repo_.findAll();
    }

    void add(std::unique_ptr<Animal> animal) {
        repo_.save(std::move(animal));
    }

    const Animal& get(const std::string& id) const {
        const auto* animal = repo_.findById(id);
        if (!animal) throw NotFoundError(id);
        return *animal;
    }

    Animal& getMutable(const std::string& id) {
        auto* animal = repo_.findById(id);
        if (!animal) throw NotFoundError(id);
        return *animal;
    }

    void performProcedure(const std::string& id) {
        auto& animal = getMutable(id);
        if (!animal.performProcedure())
            throw ConflictError("Процедуры закончились: " + id);
    }

private:
    IAnimalRepository& repo_;
};