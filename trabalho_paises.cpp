
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct pais {
    string nome;
    long long  populacao;
    long long territorio;
    long long pib;
    double natalidade;
    double mortalidade;
};

// Le os dados do arquivo
int leitura_dados(pais ponteiro[]){
    ifstream arquivo("paises.txt");
    int quantidade = 0;

    while(quantidade < 150 && arquivo >> ponteiro[quantidade].nome  
        >> ponteiro[quantidade].populacao >> ponteiro[quantidade].territorio
        >> ponteiro[quantidade].pib >> ponteiro[quantidade].natalidade >> ponteiro[quantidade].mortalidade ) {
        quantidade++;
    }

    return quantidade;
    arquivo.close();
}

// Busca um pais pelo nome
int buscarPais(pais ponteiro[], string nome) {
    for (int i = 0; i < 150; i++) {
        if (ponteiro[i].nome == nome) {
            return i;
        }
    }

    return -1;
}

// Calcula o PIB per capita
double pib_percapita(long long pib, long long populacao) {
    return (double)pib / populacao;
}

// Calcula a densidade demografica
double densidade_demografica(long long populacao, long long territorio) {
    return (double)populacao / territorio;
}

// Calcula o crescimento populacional
double taxa_crescimento(double natalidade, double mortalidade) {
    return natalidade - mortalidade;
}

int main() {
    pais *ponteiro = new pais[150];
    int opcao;

    int quantidade = leitura_dados(ponteiro);

    if (quantidade == 0) {
        cout << "Erro ao carregar os dados." << endl;
        return 0;
    }

    do {
        cout << "\n===== ANALISE GEOPOLITICA =====\n";
        cout << "1 - Consultar pais\n";
        cout << "2 - Calcular PIB per capita\n";
        cout << "3 - Calcular densidade demografica\n";
        cout << "4 - Consultar crescimento populacional\n";
        cout << "0 - Sair\n";

        cout << "\nEscolha uma opcao: ";
        cin >> opcao;

        string nome;
        int posicao;

        switch (opcao) {

            case 1:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(ponteiro, nome);

                if (posicao != -1) {
                    cout << "Pais: " << ponteiro[posicao].nome << endl;
                    cout << "Populacao: " << ponteiro[posicao].populacao << endl;
                    cout << "Territorio: " << ponteiro[posicao].territorio << " km2" << endl;
                    cout << "PIB: " << ponteiro[posicao].pib << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;

            case 2:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(ponteiro, nome);

                if (posicao != -1) {
                    cout << "PIB per capita: "
                         << pib_percapita(ponteiro[posicao].pib,
                         ponteiro[posicao].populacao) << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                posicao = 0;
                break;

            case 3:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(ponteiro, nome);

                if (posicao != -1) {
                    cout << "Densidade demografica: "
                         << densidade_demografica(
                         ponteiro[posicao].populacao,
                         ponteiro[posicao].territorio) << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;

            case 4:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(ponteiro, nome);

                if (posicao != -1) {
                    cout << "Crescimento natural: "
                         << taxa_crescimento(
                         ponteiro[posicao].natalidade,
                         ponteiro[posicao].mortalidade)
                         << " por mil habitantes." << endl;

                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;

            case 0:
                cout << "Programa encerrado." << endl;
                break;

            default:
                cout << "Opcao invalida." << endl;
        }

    } while (opcao != 0);

    return 0;
}
