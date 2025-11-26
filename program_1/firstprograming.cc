#include <iostream>     // Biblioteca para entrada/saída (equivale ao "print" do Python)

using namespace std;    // Evita ter que escrever std:: antes de cout (não existe isso em Python)

int main() {            // Função principal do programa (equivalente ao if __name__ == "__main__": em Python)

    // ---------------- VARIÁVEIS ----------------
    int idade = 25;     // Inteiro → em Python você só faria: idade = 25
    float altura = 1.75; // Float → igual ao Python: altura = 1.75
    string nome = "Jean"; // String → igual ao Python, mas precisa incluir <string> (já incluída indiretamente)

    // ---------------- SAÍDA DE DADOS ----------------
    cout << "Olá " << nome << endl;  
    // cout = print do C++
    // << é o operador de "inserir para saída" (não existe em Python)
    // endl = quebra de linha (equivale a \n)

    // ---------------- ENTRADA DE DADOS ----------------
    cout << "Digite uma idade: ";
    cin >> idade;       
    // cin = input(), mas sem conversão. Em Python você faria: idade = int(input())

    cout << "Idade digitada: " << idade << endl;


    // ---------------- IF / ELSE ----------------
    if (idade >= 18) {                      // Igual ao Python, mas precisa de ()
        cout << "Maior de idade" << endl;   // Python usaria indentação e :
    } else {
        cout << "Menor de idade" << endl;
    }

    // ---------------- LOOP FOR ----------------
    for (int i = 0; i < 5; i++) {           // Muito diferente do Python
        // Python equivalente: for i in range(5):
        cout << "i = " << i << endl;
    }

    // ---------------- ARRAY SIMPLES ----------------
    int numeros[3] = {10, 20, 30};          // Em Python seria: numeros = [10, 20, 30]

    cout << "Primeiro numero: " << numeros[0] << endl; 
    // indexação igual ao Python

    // ---------------- WHILE ----------------
    int contador = 0;
    while (contador < 3) {                  // Igual ao Python, mas com {}
        cout << "Contador: " << contador << endl;
        contador++;                         // Em Python seria contador += 1
    }

    return 0;                               // Não necessário em Python
}
