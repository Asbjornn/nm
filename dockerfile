FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    gcc gcc-multilib make binutils file valgrind gdb \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
CMD ["bash"]