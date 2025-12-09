#include <iostream>      
#include <unistd.h>      // Funções do sistema POSIX (fork, execl, getpid, getppid)
#include <sys/wait.h>    // Função waitpid para aguardar processos filhos
#include <cstdlib>       // Funções padrão da biblioteca C (exit)
#include <sys/types.h>   // Tipos de dados (pid_t)

using namespace std;

int main() {
    // Declaração das variáveis para armazenar os PIDs dos processos filhos
    pid_t pidF1, pidF2, pidN1, pidN2, pidN3, pidN4;
    // Variável para armazenar o status de saída do processo filho
    int status;

    // Imprime a mensagem inicial do processo pai P1 com seu PID
    cout << "Processo Principal P1 iniciado - PID: " << getpid() << endl;

    // Cria o primeiro processo filho F1 usando fork()
    // fork() retorna o PID do filho ao pai e 0 ao filho
    pidF1 = fork();
    
    // Se pidF1 == 0, significa que estamos no processo filho F1
    if (pidF1 == 0) {
        // Imprime mensagem do processo F1 com seu PID e o PID do pai (P1)
        cout << "Processo F1 criado - PID: " << getpid() << " | PID do Pai (P1): " << getppid() << endl;
        
        // Cria o primeiro neto N1 (filho de F1)
        pidN1 = fork();
        // Se pidN1 == 0, significa que estamos no processo N1
        if (pidN1 == 0) {
            // Imprime mensagem do processo N1
            // Processo N1 - executando comando 'ls' (lista arquivos)
            cout << "Processo N1 iniciando - PID: " << getpid() << endl;
            // execl substitui a imagem do processo atual pelo comando 'ls -la /tmp'
            // Argumentos: caminho do executável, nome do programa, argumentos, NULL
            execl("/bin/ls", "ls", "-la", "/tmp", (char*)NULL);
            // Se execl falha, termina o processo e imprime mensagem de erro
            cerr << "Erro ao executar ls em N1" << endl;
            exit(1);
        }
        
        // Cria o segundo neto N2 (filho de F1)
        pidN2 = fork();
        // Se pidN2 == 0, significa que estamos no processo N2
        if (pidN2 == 0) {
            // Imprime mensagem do processo N2
            // Processo N2 - executando comando 'date' (data e hora)
            cout << "Processo N2 iniciando - PID: " << getpid() << endl;
            // execl substitui a imagem do processo atual pelo comando 'date'
            execl("/bin/date", "date", (char*)NULL);
            // Se execl falha, termina o processo e imprime mensagem de erro
            cerr << "Erro ao executar date em N2" << endl;
            exit(1);
        }
        
        // Aguarda que o processo N1 termine antes de continuar
        // waitpid retorna o PID do processo que terminou
        waitpid(pidN1, &status, 0);
        cout << "N1 terminou" << endl;
        
        // Aguarda que o processo N2 termine antes de continuar
        waitpid(pidN2, &status, 0);
        cout << "N2 terminou" << endl;
        
        // Imprime a mensagem identificadora do processo F1
        cout << "\n=== Processo Filho F1 ===" << endl;
        cout << "Sou um processo filho!" << endl;
        // getpid() retorna o PID do processo atual (F1)
        cout << "Meu PID: " << getpid() << endl;
        // getppid() retorna o PID do processo pai (P1)
        cout << "PID do meu pai (P1): " << getppid() << endl;
        cout << "=========================\n" << endl;
        
        // Encerra o processo F1 com código de saída 0 (sucesso)
        exit(0);
    }
    
    // Cria o segundo processo filho F2 usando fork()
    pidF2 = fork();
    
    // Se pidF2 == 0, significa que estamos no processo filho F2
    if (pidF2 == 0) {
        // Imprime mensagem do processo F2 com seu PID e o PID do pai (P1)
        cout << "Processo F2 criado - PID: " << getpid() << " | PID do Pai (P1): " << getppid() << endl;
        
        // Cria o terceiro neto N3 (filho de F2)
        pidN3 = fork();
        // Se pidN3 == 0, significa que estamos no processo N3
        if (pidN3 == 0) {
            // Imprime mensagem do processo N3
            // Processo N3 - executando comando 'pwd' (diretório atual)
            cout << "Processo N3 iniciando - PID: " << getpid() << endl;
            // execl substitui a imagem do processo atual pelo comando 'pwd'
            execl("/bin/pwd", "pwd", (char*)NULL);
            // Se execl falha, termina o processo e imprime mensagem de erro
            cerr << "Erro ao executar pwd em N3" << endl;
            exit(1);
        }
        
        // Cria o quarto neto N4 (filho de F2)
        pidN4 = fork();
        // Se pidN4 == 0, significa que estamos no processo N4
        if (pidN4 == 0) {
            // Imprime mensagem do processo N4
            // Processo N4 - executando comando 'whoami' (usuário atual)
            cout << "Processo N4 iniciando - PID: " << getpid() << endl;
            // execl substitui a imagem do processo atual pelo comando 'whoami'
            execl("/bin/whoami", "whoami", (char*)NULL);
            // Se execl falha, termina o processo e imprime mensagem de erro
            cerr << "Erro ao executar whoami em N4" << endl;
            exit(1);
        }
        
        // Aguarda que o processo N3 termine antes de continuar
        waitpid(pidN3, &status, 0);
        cout << "N3 terminou" << endl;
        
        // Aguarda que o processo N4 termine antes de continuar
        waitpid(pidN4, &status, 0);
        cout << "N4 terminou" << endl;
        
        // Imprime a mensagem identificadora do processo F2
        cout << "\n=== Processo Filho F2 ===" << endl;
        cout << "Sou um processo filho!" << endl;
        // getpid() retorna o PID do processo atual (F2)
        cout << "Meu PID: " << getpid() << endl;
        // getppid() retorna o PID do processo pai (P1)
        cout << "PID do meu pai (P1): " << getppid() << endl;
        cout << "=========================\n" << endl;
        
        // Encerra o processo F2 com código de saída 0 (sucesso)
        exit(0);
    }
    
    // Aqui estamos no processo pai P1 (pidF1 > 0 e pidF2 > 0)
    
    // Aguarda que o processo F1 termine antes de continuar
    waitpid(pidF1, &status, 0);
    cout << "F1 terminou" << endl;
    
    // Aguarda que o processo F2 termine antes de continuar
    waitpid(pidF2, &status, 0);
    cout << "F2 terminou" << endl;
    
    // Imprime a mensagem identificadora do processo pai P1
    cout << "\n===== Processo Pai P1 =====" << endl;
    cout << "Sou o processo pai!" << endl;
    // getpid() retorna o PID do processo atual (P1)
    cout << "Meu PID: " << getpid() << endl;
    cout << "=============================\n" << endl;
    
    // Imprime mensagem de encerramento do programa
    cout << "Programa encerrado com sucesso!" << endl;
    
    // Retorna 0 indicando que o programa foi executado com sucesso
    return 0;
}