#pragma once
#include "animal.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class IAnimalRepository {
public:
    virtual ~IAnimalRepository() = default;
    virtual std::vector<const Animal*> findAll() const = 0;
    virtual const Animal* findById(const std::string& id) const = 0;
    virtual Animal* findById(const std::string& id) = 0;
    virtual void save(std::unique_ptr<Animal> animal) = 0;
    virtual bool remove(const std::string& id) = 0;
};

class InMemoryAnimalRepository final : public IAnimalRepository {
public:
    std::vector<const Animal*> findAll() const override {
        std::vector<const Animal*> result;
        result.reserve(data_.size());
        for (const auto& entry : data_) result.push_back(entry.second.get());
        return result;
    }

    const Animal* findById(const std::string& id) const override {
        const auto it = data_.find(id);
        return it == data_.end() ? nullptr : it->second.get();
    }

    Animal* findById(const std::string& id) override {
        const auto it = data_.find(id);
        return it == data_.end() ? nullptr : it->second.get();
    }

    void save(std::unique_ptr<Animal> animal) override {
        const std::string id = animal->id();
        data_[id] = std::move(animal);
    }

    bool remove(const std::string& id) override {
        return data_.erase(id) > 0;
    }

private:
    std::map<std::string, std::unique_ptr<Animal>> data_;
};