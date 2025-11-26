#include <iostream>   // Biblioteca para entrada e saída (cout, cin)
#include <string>     // Biblioteca para trabalhar com strings
#include <map>        // Estrutura de dicionário (chave → valor), semelhante ao dict do Python
#include <vector>     // Vetor dinâmico, equivalente a list do Python
#include <fstream>    // Para ler e escrever arquivos
#include <ctime>      // Para usar a função time()
#include <cstdlib>    // Para srand(), rand(), exit()
using namespace std;

// ======================================================================
// VARIÁVEIS GLOBAIS DO JOGO
// ======================================================================

// Palavra secreta que será adivinhada pelo jogador
string palavra_secreta;

// Map para registrar quais letras já foram chutadas
// Ex.: chutou['A'] = true;
map<char, bool> chutou;

// Vetor para registrar APENAS os erros
vector<char> chutes_errados;

// ======================================================================
// FUNÇÕES DO JOGO
// ======================================================================

// Verifica se o chute existe dentro da palavra secreta
bool letra_existe(char chute){
    // "for(char letra : palavra_secreta)" percorre cada caractere da string
    for(char letra : palavra_secreta){
        if(chute == letra){
            return true; // Encontrou a letra
        }
    }
    return false; // Não encontrou
}

// Verifica se ainda existem letras não descobertas
bool nao_acertou(){
    for(char letra : palavra_secreta){
        // Se uma letra ainda não foi chutada, o jogador não ganhou
        if(!chutou[letra]){
            return true; 
        }
    }
    return false;
}

// Verifica se o jogador ainda não atingiu o limite de erros (5)
bool nao_enforcou(){
    return chutes_errados.size() < 5;
}

// Cabeçalho bonitinho do jogo
void imprime_cabecalho(){
    cout << "*********************" << endl;
    cout << "*** Jogo da Forca ***" << endl;
    cout << "*********************" << endl;
    cout << endl;
}

// Exibe as letras erradas já chutadas
void imprime_erros(){
    cout << "Chutes errados: ";
    for(char letra : chutes_errados){
        cout << letra << " ";
    }
    cout << endl;
}

// Exibe a palavra em progresso (letras acertadas e underscores)
void imprime_palavra(){
    for(char letra : palavra_secreta){
        if(chutou[letra]){
            cout << letra << " ";
        }
        else{
            cout << "_ ";
        }
    }
    cout << endl;
}

// Lê um chute do usuário e salva como correto ou errado
void chuta(){
    cout << "Seu chute: ";
    char chute;
    cin >> chute; // Lê um caractere da entrada

    chutou[chute] = true; // Marca que essa letra foi chutada

    if(letra_existe(chute)){
        cout << "Você acertou! Seu chute está na palavra." << endl;
    }
    else{
        cout << "Você errou! Seu chute não está na palavra." << endl;
        chutes_errados.push_back(chute); // Adiciona ao vetor de erros
    }
    cout << endl;
}

// Lê a lista de palavras do arquivo palavras.txt
vector<string> le_arquivo(){
    ifstream arquivo;     // Cria um objeto para leitura
    arquivo.open("palavras.txt");

    if(arquivo.is_open()){
        int quantidade_palavras;
        arquivo >> quantidade_palavras; // Lê a quantidade inicial

        vector<string> palavras_do_arquivo;

        // Lê cada palavra do arquivo
        for(int i = 0; i < quantidade_palavras; i++){
            string palavra_lida;
            arquivo >> palavra_lida;
            palavras_do_arquivo.push_back(palavra_lida);
        }

        arquivo.close();
        return palavras_do_arquivo;
    }
    else{
        // Se não abriu o arquivo, encerra o programa
        cout << "Não foi possível acessar o banco de palavras." << endl;
        exit(0);
    }
}

// Sorteia uma palavra aleatória dentro do vetor
void sorteia_palavra(){
    vector<string> palavras = le_arquivo();

    srand(time(NULL));         // Semeia o gerador de números aleatórios
    int indice_sorteado = rand() % palavras.size(); // Sorteia um índice

    // ATENÇÃO: se palavras.size() == 0 → erro (divisão por zero)

    palavra_secreta = palavras[indice_sorteado];
}

// Salva uma lista de palavras no arquivo
void salva_arquivo(vector<string> nova_lista){
    ofstream arquivo;    // Objeto para escrita
    arquivo.open("palavras.txt");

    if(arquivo.is_open()){
        // A primeira linha é a quantidade total
        arquivo << nova_lista.size() << endl;

        // Depois salva cada palavra em uma linha
        for(string palavra : nova_lista){
            arquivo << palavra << endl;
        }

        arquivo.close();
    }
    else{
        cout << "Não foi possível acessar o banco de palavras." << endl;
        exit(0);
    }
}

// Adiciona nova palavra ao banco
void adiciona_palavra(){
    cout << "Digite a nova palavra, usando letras maiúsculas." << endl;
    string nova_palavra;
    cin >> nova_palavra;

    vector<string> lista_palavras = le_arquivo();
    lista_palavras.push_back(nova_palavra);

    salva_arquivo(lista_palavras);
}

// ======================================================================
// FUNÇÃO PRINCIPAL
// ======================================================================

int main () {
    imprime_cabecalho();   // Mostra o título

    le_arquivo();          // Lê o arquivo (embora não seja necessário aqui)
    sorteia_palavra();     // Escolhe uma palavra secreta

    // Loop principal: continua enquanto:
    //  → não acertou toda a palavra
    //  → não atingiu 5 erros
    while(nao_acertou() && nao_enforcou()){
        imprime_erros();
        imprime_palavra();
        chuta();           // Lê o chute e processa
    }

    // Resultado final
    cout << "Fim de jogo!" << endl;
    cout << "A palavra secreta era: " << palavra_secreta << endl;

    if(nao_acertou()){
        cout << "Você perdeu! Tente novamente!" << endl;
    }
    else{
        cout << "Parabéns! Você acertou a palavra secreta!" << endl;

        // Pergunta se deseja adicionar palavra ao banco
        cout << "Você deseja adicionar uma nova palavra ao banco? (S/N) ";
        char resposta;
        cin >> resposta;

        if(resposta == 'S'){
            adiciona_palavra();
        }
    }
}
