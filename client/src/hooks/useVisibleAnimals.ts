import { useMemo } from "react";
import type { Animal } from "../types";

const collator = new Intl.Collator("ru");

export function useVisibleAnimals(
  animals: Animal[] | null,
  search: string,
): Animal[] {
  return useMemo(() => {
    const query = search.trim().toLowerCase();

    return (animals ?? [])
      .filter(a => {
        const label = "name" in a ? a.name : a.tag;
        return (
          a.species.toLowerCase().includes(query) ||
          label.toLowerCase().includes(query)
        );
      })
      .sort((a, b) => {
        const la = "name" in a ? a.name : a.tag;
        const lb = "name" in b ? b.name : b.tag;
        return collator.compare(la, lb);
      });
  }, [animals, search]);
}