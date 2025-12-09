FROM ubuntu:latest

RUN apt-get update && apt-get install -y \
    g++ \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY 1_thread.cpp 1_processo.cpp 3_threads.cpp 3_processos.cpp Makefile ./

RUN make all

CMD ["make", "run"]