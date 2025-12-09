#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <thread>
#include <vector>


double avg = 0, med = 0, std_dvt = 0;

void average(std::vector<int> &vetor) {
  double soma = 0;

  for (int valor : vetor) {
    soma += valor;
  }

  avg = soma / vetor.size();
}

void calc_median(std::vector<int> &vetor) {
  std::sort(vetor.begin(), vetor.end());
  int tamanho = vetor.size();

  med = (vetor[tamanho / 2 - 1] + vetor[tamanho / 2]) / 2.0;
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

  std_dvt = sqrt(somaQuadrados / vetor.size());
}

std::vector<int> generateArray() {
  std::vector<int> vetor(10000);

  for (int i = 0; i < 10000; i++) {
    vetor[i] = rand() % 101;
  }

  return vetor;
}

int main() {
    std::cout << "\n===== 3 THREADS =====" << '\n';

  std::vector<int> numbers = generateArray();

  auto begin = std::chrono::high_resolution_clock::now();

  std::thread t_avg(average, std::ref(numbers));
  std::thread t_median(calc_median, std::ref(numbers));
  std::thread t_std_deviation(std_desviation, std::ref(numbers));

  t_avg.join();
  t_median.join();
  t_std_deviation.join();

  auto end = std::chrono::high_resolution_clock::now();

  std::chrono::duration<double> total_time = end - begin;

  std::cout << "Tempo total: " << total_time.count() << " s" << std::endl;
  std::cout << "Media = " << avg << std::endl;
  std::cout << "Mediana = " << med << std::endl;
  std::cout << "Desvio padrao = " << std_dvt << std::endl;


  std::cout << std::endl;
  return 0;
}
