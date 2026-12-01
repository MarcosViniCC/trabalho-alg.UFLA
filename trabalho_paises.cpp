
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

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
int leitura_dados(pais paises[]){
    ifstream arquivo("paises.txt");
    if (!arquivo.is_open()) {
        cout << "Nao foi possivel abrir paises.txt" << endl;
        return 0;
    }
    int quantidade = 0;

    while(quantidade < 150 && arquivo >> paises[quantidade].nome  
        >> paises[quantidade].populacao >> paises[quantidade].territorio
        >> paises[quantidade].pib >> paises[quantidade].natalidade >> paises[quantidade].mortalidade ) {
        quantidade++;
    }

    arquivo.close();
    return quantidade;
}

// Busca um pais pelo nome
int buscarPais(pais paises[], string nome) {
    for (int i = 0; i < 150; i++) {
        if (paises[i].nome == nome) {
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
double taxa(double natalidade, double mortalidade) {
    return natalidade - mortalidade;
}

long long crescimento_populacional(long long populacao, double r, int t){
    r = r/ 1000.0;
    double populacao_final;
    double rt = r * (double)t;
    populacao_final = (double)populacao * exp(rt);
    return (long long)populacao_final;
}

int main() {
    pais *paises = new pais[150];
    int opcao;

    int quantidade = leitura_dados(paises);

    if (quantidade == 0) {
        cout << "Erro ao carregar os dados." << endl;
        return 0;
    }

    do {
        cout << endl;
        cout << "\n===== ANALISE GEOPOLITICA =====\n";
        cout << "1 - Consultar pais\n";
        cout << "2 - Calcular PIB per capita\n";
        cout << "3 - Calcular densidade demografica\n";
        cout << "4 - Consultar crescimento populacional\n";
        cout << "5 - Comparar paises\n";
        cout << "0 - Sair\n";

        cout << "\nEscolha uma opcao: ";
        cin >> opcao;

        string nome, nome_1, nome_2;
        int posicao, posicao_1, posicao_2;
        int tempo;
        float taxa_crescimento;
        int populacao_esperada;
        int variacao_populacional;
        float per_capita1, per_capita2;

        switch (opcao) {

            case 1:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(paises, nome);

                if (posicao != -1) {
                    cout << "Pais: " << paises[posicao].nome << endl;
                    cout << "Populacao: " << paises[posicao].populacao << endl;
                    cout << "Territorio: " << paises[posicao].territorio << " km2" << endl;
                    cout << "PIB: " << paises[posicao].pib << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;

            case 2:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(paises, nome);

                if (posicao != -1) {
                    cout << "PIB per capita: "
                         << pib_percapita(paises[posicao].pib,
                         paises[posicao].populacao) << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                posicao = 0;
                break;

            case 3:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(paises, nome);

                if (posicao != -1) {
                    cout << "Densidade demografica: "
                         << densidade_demografica(
                         paises[posicao].populacao,
                         paises[posicao].territorio) << endl;
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;

            case 4:
                cout << "Digite o nome do pais: ";
                cin >> nome;

                posicao = buscarPais(paises, nome);

                if (posicao != -1) {
                    taxa_crescimento = taxa(
                    paises[posicao].natalidade,
                    paises[posicao].mortalidade);
                    cout << " A taxa media de crescimento, no atual instante, e: "
                    << taxa_crescimento << " em  mil habitantes" << endl << endl;
                    cout << "Consulte a variacao populacional esperada em determinado tempo!" << endl;
                    cout << "Digite um tempo desejado, em anos: ";
                    cin >> tempo;
                    populacao_esperada = crescimento_populacional(paises[posicao].populacao, taxa_crescimento, tempo);
                    variacao_populacional = populacao_esperada - paises[posicao].populacao;
                    cout << "No ritmo atual, a populacao esperado para a/o " << paises[posicao].nome << " em " << tempo
                    << " anos e de " << populacao_esperada << " habitantes, ";
                    if(variacao_populacional > 0){
                        cout << "Totalizando um aumneto de " << variacao_populacional << " habitantes";
                    }else {
                        cout << "Totalizando um decrescimento de " << variacao_populacional<< " habitantes";
                    }
                } else {
                    cout << "Pais nao encontrado." << endl;
                }
                break;
            case 5:
                    cout << "Digite o nome do pais 1: ";
                    cin >> nome_1;
                    cout << endl << "Agora digite o segundo pais a ser comparado: ";
                    cin >> nome_2;
                    posicao_1 = buscarPais(paises, nome_1);
                    posicao_2 = buscarPais(paises, nome_2);
                    if(posicao_1 && posicao_2 != -1){
                        cout << "Paises: " << nome_1 << "  e  " << nome_2 << endl;
                        cout << "Populacao " << paises[posicao_1].populacao << " / " << paises[posicao_2].populacao << endl; 
                        cout << "Territorio " << paises[posicao_1].territorio << " / " << paises[posicao_2].territorio << endl;
                        per_capita1 = pib_percapita(paises[posicao_1].pib, paises[posicao_1].populacao);
                        per_capita2 = pib_percapita(paises[posicao_2].pib, paises[posicao_2].populacao);
                        cout << "PIB (em dolares) " << paises[posicao_1].pib << " / " << paises[posicao_2].pib;  
                    } else{
                        cout << "Pias nao encontrado";
                    }
                break;
            case 0:
                cout << "Programa encerrado." << endl;
                break;

            default:
                cout << "Opcao invalida." << endl;
        }

    } while (opcao != 0);

    delete []paises;

    return 0;
}
