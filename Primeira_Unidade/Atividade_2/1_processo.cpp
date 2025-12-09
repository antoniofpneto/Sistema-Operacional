#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

int main() {
    std::cout << "\n===== 1 PROCESSO =====" << '\n';
  std::vector<int> numbers(10000);

  // Preenche array
  for (int i = 0; i < 10000; i++) {
    numbers[i] = rand() % 101;
  }

  auto begin = std::chrono::high_resolution_clock::now();

  // Media
  double soma = 0;
  for (int i = 0; i < 10000; i++) {
    soma += numbers[i];
  }
  double avg = soma / 10000;

  // Mediana
  int n = numbers.size();
  std::sort(numbers.begin(), numbers.end());
  double med = (numbers[n / 2 - 1] + numbers[n / 2]) / 2.0;

  // Desvio padrão
  double somaQuadrados = 0;
  for (int i = 0; i < 10000; i++) {
    somaQuadrados += pow(numbers[i] - avg, 2);
  }
  double std_dvt = sqrt(somaQuadrados / 10000);

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> total_time = end - begin;

  std::cout << "Tempo total: " << total_time.count() << " s" << std::endl;
  std::cout << "Media = " << avg << std::endl;
  std::cout << "Mediana = " << med << std::endl;
  std::cout << "Desvio padrao = " << std_dvt << std::endl;

  return 0;
}
