#include "vet/animal.h"
#include "vet/errors.h"
#include "vet/in_memory_repo.h"
#include "vet/vet_service.h"
#include <iostream>
#include <memory>

void run() {
    InMemoryAnimalRepository repo;
    VetService service(repo);

    repo.save(std::make_unique<Pet>("a-1", "кот", "Барс", 3, "M", 2));
    repo.save(std::make_unique<FarmAnimal>("a-2", "корова", "001", 5, "F", 1));
    repo.save(std::make_unique<ExoticAnimal>("a-3", "попугай", "Кеша", 2, "M", 1, 25.5));

    std::cout << "=== Каталог ===\n";
    for (const auto* a : service.catalogue())
        std::cout << '[' << a->type() << "] " << a->describe() << '\n';

    std::cout << "\n=== Выдача процедуры a-2 ===\n";
    service.performProcedure("a-2");
    std::cout << "Осталось процедур: " << service.get("a-2").procedureRemained() << '\n';

    std::cout << "\n=== Попытка выдать ещё раз a-2 ===\n";
    service.performProcedure("a-2");

    std::cout << "\n=== Запрос несуществующего ===\n";
    service.get("a-99");

    std::cout << "\n=== Валидация ===\n";
    throw ValidationError("species", "Вид животного не указан");
}

int main() {
    try {
        run();
        return 0;
    } catch (const VetError& e) {
        std::cerr << '[' << e.code() << "] " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[INTERNAL] " << e.what() << '\n';
        return 2;
    }
}