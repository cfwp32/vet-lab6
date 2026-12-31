import { useEffect, useState } from "react";
import { api } from "../api/ApiClient";
import { ApiError } from "../api/ApiError";

function describeError(e: unknown): string {
  if (!(e instanceof ApiError)) {
    return e instanceof Error ? e.message : "Неизвестная ошибка";
  }
  if (e.status === 400) return `Ошибка валидации: ${e.message}`;
  if (e.status === 404) return "Запись не найдена";
  if (e.status === 409) return `Конфликт: ${e.message}`;
  return "Сервер недоступен, попробуйте позже";
}

export function useFetch<T>(path: string) {
  const [data, setData] = useState<T | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    const controller = new AbortController();
    setLoading(true);
    setError(null);

    api.get<T>(path, controller.signal)
      .then(result => {
        setData(result);
        setLoading(false);
      })
      .catch((e: unknown) => {
        if (controller.signal.aborted) return;
        setError(describeError(e));
        setLoading(false);
      });

    return () => controller.abort();
  }, [path]);

  return { data, loading, error };
}