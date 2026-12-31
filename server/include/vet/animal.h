#pragma once
#include <string>
#include <utility>

class Animal {
public:
    virtual ~Animal() = default;

    virtual std::string type() const = 0;
    virtual std::string describe() const = 0;

    const std::string& id() const noexcept { return id_; }
    const std::string& species() const noexcept { return species_; }
    int age() const noexcept { return age_; }
    const std::string& gender() const noexcept { return gender_; }
    int procedureTotal() const noexcept { return procedureTotal_; }
    int procedureRemained() const noexcept { return procedureRemained_; }

    virtual bool performProcedure() {
        if (procedureRemained_ == 0) return false;
        --procedureRemained_;
        return true;
    }

protected:
    Animal(std::string id, std::string species, int age,
           std::string gender, int procedureTotal)
        : id_(std::move(id)),
          species_(std::move(species)),
          age_(age),
          gender_(std::move(gender)),
          procedureTotal_(procedureTotal),
          procedureRemained_(procedureTotal) {}

    std::string id_;
    std::string species_;
    int age_ = 0;
    std::string gender_;
    int procedureTotal_ = 0;
    int procedureRemained_ = 0;
};

class Pet final : public Animal {
public:
    Pet(std::string id, std::string species, std::string name, int age,
        std::string gender, int procedureTotal)
        : Animal(std::move(id), std::move(species), age, std::move(gender), procedureTotal),
          name_(std::move(name)) {}

    std::string type() const override { return "Домашние животные"; }
    std::string describe() const override {
        return species_ + ": " + name_ + ", " + std::to_string(age_) + " лет";
    }
    const std::string& name() const noexcept { return name_; }

private:
    std::string name_;
};

class FarmAnimal final : public Animal {
public:
    FarmAnimal(std::string id, std::string species, std::string tag, int age,
               std::string gender, int procedureTotal)
        : Animal(std::move(id), std::move(species), age, std::move(gender), procedureTotal),
          tag_(std::move(tag)) {}

    std::string type() const override { return "Скот"; }
    std::string describe() const override {
        return species_ + " #" + tag_ + ", " + std::to_string(age_) + " лет";
    }
    const std::string& tag() const noexcept { return tag_; }

private:
    std::string tag_;
};

class ExoticAnimal final : public Animal {
public:
    ExoticAnimal(std::string id, std::string species, std::string name, int age,
                 std::string gender, int procedureTotal, double temperature)
        : Animal(std::move(id), std::move(species), age, std::move(gender), procedureTotal),
          name_(std::move(name)), temperature_(temperature) {}

    std::string type() const override { return "Экзотические животные"; }
    std::string describe() const override {
        return species_ + ": " + name_ + ", " + std::to_string(age_) + " лет, " +
               std::to_string(temperature_) + " C";
    }
    const std::string& name() const noexcept { return name_; }
    double temperature() const noexcept { return temperature_; }

private:
    std::string name_;
    double temperature_ = 0.0;
};