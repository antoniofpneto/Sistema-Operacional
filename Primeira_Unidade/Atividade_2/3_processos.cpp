#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>


// Variáveis compartilhadas entre processos
double *avg;
double *med;
double *std_dvt;

void average(std::vector<int> &vetor) {
  double soma = 0;

  for (int valor : vetor) {
    soma += valor;
  }

  *avg = soma / vetor.size();
}

void calc_median(std::vector<int> &vetor) {
  std::sort(vetor.begin(), vetor.end());
  int tamanho = vetor.size();

  *med = (vetor[tamanho / 2 - 1] + vetor[tamanho / 2]) / 2.0;
}

void std_desviation(std::vector<int> &vetor) {
  double soma = 0;
  for (int valor : vetor) {
    soma += valor;
  }
  double media = soma / vetor.size();

  double somaQuadrados = 0;
  for (int valor : vetor) {
    somaQuadrados += pow(valor - media, 2);
  }

  *std_dvt = sqrt(somaQuadrados / vetor.size());
}

std::vector<int> generateArray() {
  std::vector<int> vetor(10000);

  for (int i = 0; i < 10000; i++) {
    vetor[i] = rand() % 101;
  }

  return vetor;
}

int main() {
  std::cout << "===== 3 PROCESSOS =====" << std::endl;

  avg = (double *)mmap(NULL, sizeof(double), PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  med = (double *)mmap(NULL, sizeof(double), PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  std_dvt = (double *)mmap(NULL, sizeof(double), PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);

  std::vector<int> numbers = generateArray();

  auto begin = std::chrono::high_resolution_clock::now();

  pid_t p_avg = fork();
  if (p_avg == 0) {
    average(numbers);
    exit(0);
  }

  pid_t p_median = fork();
  if (p_median == 0) {
    calc_median(numbers);
    exit(0);
  }

  pid_t p_std_dvt = fork();
  if (p_std_dvt == 0) {
    std_desviation(numbers);
    exit(0);
  }

  waitpid(p_avg, NULL, 0);
  waitpid(p_median, NULL, 0);
  waitpid(p_std_dvt, NULL, 0);

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> total_time = end - begin;

  std::cout << "Tempo total: " << total_time.count() << " s" << std::endl;
  std::cout << "Media = " << *avg << std::endl;
  std::cout << "Mediana = " << *med << std::endl;
  std::cout << "Desvio padrao = " << *std_dvt << std::endl;

  std::cout << std::endl;

  munmap(avg, sizeof(double));
  munmap(med, sizeof(double));
  munmap(std_dvt, sizeof(double));

  return 0;
}