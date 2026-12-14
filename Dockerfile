#Get baseline minimal linux image and install Rust Compiler and Libc dependencies

FROM debian:trixie

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential musl musl-dev musl-tools curl ca-certificates \
    && rm -rf /var/lib/apt/lists/*

RUN curl https://sh.rustup.rs -sSf | sh -s -- -y \
    --profile minimal --default-toolchain stable \
    -t x86_64-unknown-linux-musl
ENV PATH=/root/.cargo/bin:$PATH 

#Install qemu for testing environment

RUN apt-get update && apt-get install -y --no-install-recommends \
    qemu-system-x86 cpio gzip linux-image-amd64 \
    && rm -rf /var/lib/apt/lists/*
ENV PATH=/root/.cargo/bin:$PATH

# Sanity checks: fail the build if anything is missing
RUN ls /boot/vmlinuz-* \
    && musl-gcc --version \
    && cargo --version \
    && qemu-system-x86_64 --version

#Set work dir

WORKDIR /work