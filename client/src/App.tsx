import { ErrorBoundary } from "./components/ErrorBoundary";
import { useState } from "react";
import { AnimalCard } from "./components/AnimalCard";
import { AddAnimalForm } from "./components/AddAnimalForm";
import { useFetch } from "./hooks/useFetch";
import { useVisibleAnimals } from "./hooks/useVisibleAnimals";
import type { Animal } from "./types";

export default function App() {
  const { data: animals, loading, error } = useFetch<Animal[]>("/animals.json");
  const [search, setSearch] = useState("");
  const [localAnimals, setLocalAnimals] = useState<Animal[] | null>(null);
  const source = localAnimals ?? animals;
  const visible = useVisibleAnimals(source, search);

  function handleAdd(animal: Animal) {
    setLocalAnimals(prev => [...(prev ?? animals ?? []), animal]);
  }

  if (loading) return <p>Загрузка…</p>;
  if (error) return <p>Ошибка: {error}</p>;

  return (
  <main className="catalog">
    <AddAnimalForm onAdd={handleAdd} />

    <input
      placeholder="Поиск по виду или кличке"
      value={search}
      onChange={e => setSearch(e.target.value)}
    />

    <ErrorBoundary>
      {visible.length === 0 ? (
        <p>Каталог пуст</p>
      ) : (
        visible.map(animal => (
          <AnimalCard key={animal.id} animal={animal} />
        ))
      )}
    </ErrorBoundary>
  </main>
);
}