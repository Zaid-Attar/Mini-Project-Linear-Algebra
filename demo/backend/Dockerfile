# Multi-stage Dockerfile for LASC Web Demo C++17 Backend
# Build context MUST be the repository root so both lasc/ and demo/backend/ are available:
#   docker build -f demo/backend/Dockerfile -t lasc-backend .

FROM debian:bookworm-slim AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ca-certificates \
  && rm -rf /var/lib/apt/lists/*

WORKDIR /src

# Copy the header-only LASC C++17 library and backend sources
COPY lasc ./lasc
COPY demo/backend ./demo/backend

# Configure, build, and run unit tests from a clean build directory
RUN cmake -S demo/backend -B demo/backend/build -DCMAKE_BUILD_TYPE=Release \
 && cmake --build demo/backend/build --target lasc_demo_backend lasc_demo_tests -j"$(nproc)" \
 && ctest --test-dir demo/backend/build --output-on-failure

FROM debian:bookworm-slim AS runtime

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
  && rm -rf /var/lib/apt/lists/* \
  && useradd --create-home --shell /usr/sbin/nologin lasc

COPY --from=builder /src/demo/backend/build/lasc_demo_backend /usr/local/bin/lasc_demo_backend

USER lasc

# Render provides PORT at runtime; 10000 is the standard Render default fallback
ENV PORT=10000
EXPOSE 10000

CMD ["/usr/local/bin/lasc_demo_backend"]

