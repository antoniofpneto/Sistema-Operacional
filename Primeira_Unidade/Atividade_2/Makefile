CXX = g++

SOURCES = 1_thread.cpp 1_processo.cpp 3_threads.cpp 3_processos.cpp

TARGETS = 1_thread 1_processo 3_threads 3_processos

all: $(TARGETS)

1_thread: 1_thread.cpp
	$(CXX) $< -o $@

1_processo: 1_processo.cpp
	$(CXX) $< -o $@

3_threads: 3_threads.cpp
	$(CXX) $< -o $@

3_processos: 3_processos.cpp
	$(CXX) $< -o $@

run: all
	./1_thread
	./1_processo
	./3_threads
	./3_processos

clean:
	rm -f $(TARGETS)

.PHONY: all run clean
