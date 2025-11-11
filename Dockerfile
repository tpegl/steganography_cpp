FROM node:18@sha256:7c7f51ccbe1293ef7ddfdaef5932a3b007b681c5cd369743b246ca1dc8dc4346

ARG DEBIAN_FRONTEND=noninteractive
ARG OPENCV_VERSION=4.7.0

ENV ZLIB_VERSION=1.2.11 LIBPNG_VERSION=1.6.37
ENV PKG_CONFIG_PATH=/usr/local/lib64/pkgconfig:/usr/lib/pkgconfig LD_LIBRARY_PATH=${LD_LIBRARY_PATH}:/usr/local/lib PATH=/usr/local/bin:$PATH LANG=C.UTF-8 PNG_PP_VERSION=0.2.10

RUN apt-get update && \
    apt-get install -y zlib1g-dev libpng-dev build-essential gcc g++ cmake make libspdlog-dev unzip  \
    gnupg software-properties-common --no-install-recommends --fix-missing && \
    rm -rf /var/lib/apt/lists/* && \
    apt-get remove -y build-essential && \
    apt-get clean && \
    rm -rf /var/cache/apt && apt-get clean && \
    mkdir /app && \
    mkdir /app/steganography

WORKDIR /app/steganography

COPY . .

RUN npm install && chown -R node:node /app
