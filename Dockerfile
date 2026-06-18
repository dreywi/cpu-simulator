# ── Стадия 1: сборка и тестирование ──────────────────────────────────────────
FROM ubuntu:24.04 AS builder

# Устанавливаем зависимости
RUN apt-get update && apt-get install -y \
    cmake \
    g++ \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

# Копируем исходный код
WORKDIR /app
COPY . .

# Собираем проект
RUN cmake -S . -B build && \
    cmake --build build --parallel

# Запускаем тесты
RUN cd build && ctest --output-on-failure

# ── Стадия 2: финальный образ (только бинарник) ───────────────────────────────
FROM ubuntu:24.04 AS runtime

WORKDIR /app

# Копируем только исполняемый файл из стадии сборки
COPY --from=builder /app/build/cpu_sim .

# Точка входа — симулятор
ENTRYPOINT ["./cpu_sim"]
