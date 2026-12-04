# Use GCC to compile the application.
FROM gcc:14-bookworm AS builder

WORKDIR /app

COPY src/ ./src/

RUN gcc -Wall -Wextra -02 src/main.c -o server

# Create the final runtime enviroment.
FROM debian:bookworm-slim

WORKDIR /app

COPY --from=builder /app/server ./server

# Render's default web service port.
EXPOSE 10000

CMD ["./server"]
