# SPDX-License-Identifier: Apache-2.0
FROM alpine:3.20 AS build
RUN apk add --no-cache build-base cmake ninja
WORKDIR /src
COPY . .
RUN cmake -S . -B build -G Ninja -D CMAKE_BUILD_TYPE=Release -D HYPERGRID_ENABLE_TESTS=ON &&     cmake --build build && ctest --test-dir build --output-on-failure

FROM alpine:3.20
WORKDIR /app
COPY --from=build /src/build/apps /app/
ENTRYPOINT ["/app/hypergrid-cli"]
