#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <locale.h>
#include <stdbool.h>
#define FILENAME_CONTAS "contas.dat"
#define FILENAME_SENHAS "senhas.dat"

typedef struct {
    char tipo[20];  
    float valor;     
    char data[20];   
} Transacao;

typedef struct {
    char tipo[50];
    int numero;
} Senha;


typedef struct No {
    Senha senha;
    struct No* proximo;
} No;


typedef struct {
    No* inicio;
    No* fim;
} Fila;


struct Conta {
    int numeroConta;
    int senha;
    float saldo;
    char nome[150];
    char CPF[11]; 
    Transacao transacoes[100]; 
    int numTransacoes; 
};
struct Conta contas[100];
int numContas = 0;

void salvarEmArquivo(Conta contas[], int numContas) {
    FILE *arquivo = fopen("contas.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    fprintf(arquivo, "%-10s %-10s %-30s %-15s %-10s %-10s\n",
            "Número", "Senha", "Nome", "CPF", "Saldo", "Transações");
    fprintf(arquivo, "---------------------------------------------------------------\n");

    for (int i = 0; i < numContas; i++) {
        fprintf(arquivo, "%-10d %-10d %-30s %-15s %-10.2f %-10d\n",
                contas[i].numeroConta, contas[i].senha, contas[i].nome,
                contas[i].CPF, contas[i].saldo, contas[i].numTransacoes);
    }

    fclose(arquivo);
    printf("Contas salvas com sucesso no arquivo!\n");
}

void carregarContas(struct Conta contas[], int* numContas) {
   FILE* file = fopen("contas.dat", "rb");
    if (!file) {
        printf("Nenhuma conta encontrada. Iniciando com 0 contas.\n");
        return;
    }

    fread(numContas, sizeof(int), 1, file);  // Lê a quantidade de contas
    fread(contas, sizeof(struct Conta), *numContas, file);  // Lê as contas

    fclose(file);
    printf("Contas carregadas com sucesso!\n");
}



int contaExiste(Conta contas[], int numContas, int numeroConta) {
    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numeroConta) {
            return 1;
        }
    }
    return 0;
}
int cpfExiste(Conta contas[], int numContas, const char CPF[11]) {
    for (int i = 0; i < numContas; i++) {
        if (strcmp(contas[i].CPF, CPF) == 0) {
            return 1;
        }
    }
    return 0;
}
int gerarNumeroConta(Conta contas[], int numContas) {
    int numeroConta;
    do {
        numeroConta = (rand() % 1001)+ 10000;
    } while (contaExiste(contas, numContas, numeroConta));
    return numeroConta;
}

int validarCPF(const char CPF[12]) {
    if (strlen(CPF) != 11) {
        return 0;
    }
    
    return 1;  
}


void aberturaConta(Conta contas[], int *numContas) {
    char CPF[12];
    printf("Informe o CPF (11 dígitos): ");
    scanf("%s", CPF);
    if (!validarCPF(CPF)) {
        printf("Erro: CPF inválido.\n");
        return;
    }

    if (cpfExiste(contas, *numContas, CPF)) {
        printf("Erro: Já existe uma conta registrada com este CPF.\n");
        return;
    }

    contas[*numContas].numeroConta = gerarNumeroConta(contas, *numContas);
    printf("Informe a senha da conta: ");
    scanf("%d", &contas[*numContas].senha);
    
    printf("Informe nome completo: ");
    scanf(" %[^\n]s", contas[*numContas].nome); 

    strcpy(contas[*numContas].CPF, CPF);

    do {
        printf("Qual o valor do depósito? ");
        scanf("%f", &contas[*numContas].saldo);

        if (contas[*numContas].saldo < 0) {
            printf("Erro: O valor do depósito deve ser positivo.\n");
        }
    } while (contas[*numContas].saldo < 0);

    (*numContas)++;
    printf("Conta aberta com sucesso!\nNumero da conta: %d\n", contas[*numContas - 1].numeroConta);
	// Salva as contas no arquivo
    salvarEmArquivo(contas, *numContas);
}


void encerrarConta(struct Conta contas[], int *numContas) {
    int numConta, senha;
    printf("Informe o numero da conta a ser encerrada: ");
    scanf("%d", &numConta);
    printf("Informe a senha da conta: ");
    scanf("%d", &senha);

    for (int i = 0; i < *numContas; i++) {
        if (contas[i].numeroConta == numConta && contas[i].senha == senha) {
            for (int j = i; j < *numContas - 1; j++) {
                contas[j] = contas[j + 1];
            }
            (*numContas)--;
            printf("Conta encerrada com sucesso!\n");
            return;
        }
    }
    printf("Conta não encontrada ou senha incorreta!\n");
}
void registrarTransacao(struct Conta* conta, const char* tipo, float valor) {
    if (conta->numTransacoes < 100) {
        strcpy(conta->transacoes[conta->numTransacoes].tipo, tipo);
        conta->transacoes[conta->numTransacoes].valor = valor;
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        sprintf(conta->transacoes[conta->numTransacoes].data, "%02d/%02d/%04d %02d:%02d:%02d",
                tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900, tm.tm_hour, tm.tm_min, tm.tm_sec);
        conta->numTransacoes++;
    }
}


void verificarSaldo(struct Conta contas[], int numContas) {
    int numConta, senha;
    printf("Informe o numero da conta: ");
    scanf("%d", &numConta);
    printf("Informe a senha da conta: ");
    scanf("%d", &senha);
    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numConta && contas[i].senha == senha) {
            printf("O numero da conta: %d\nNome: %s\nCPF: %s\nSaldo: %.2f\n",
                   contas[i].numeroConta, contas[i].nome, contas[i].CPF, contas[i].saldo);
            return;
        }
    }
    printf("Conta não encontrada ou senha incorreta!\n");
   
}
void transferencia(struct Conta contas[], int numContas){
    int numContaOrigem, numContaDestino, senhaOrigem;
    float valor;
    printf("Informe o numero da conta de origem: ");
    scanf("%d", &numContaOrigem);
    printf("Informe a senha da conta de origem: ");
    scanf("%d", &senhaOrigem);
    printf("Informe o numero da conta de destino: ");
    scanf("%d", &numContaDestino);
    printf("Informe o valor a ser transferido: ");
    scanf("%f", &valor);

    if (valor <= 0) {
        printf("Erro: O valor da transferência deve ser maior que zero.\n");
        return;
    }

    int indiceOrigem = -1, indiceDestino = -1;
    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numContaOrigem && contas[i].senha == senhaOrigem) {
            indiceOrigem = i;
        }
        if (contas[i].numeroConta == numContaDestino) {
            indiceDestino = i;
        }
    }

    if (indiceOrigem == -1) {
        printf("Erro: A conta de origem não encontrada ou senha incorreta.\n");
        return;
    }

    if (indiceDestino == -1) {
        printf("Erro: A conta de destino não encontrada.\n");
        return;
    }

    if (contas[indiceOrigem].saldo < valor) {
        printf("Erro: O saldo insuficiente na conta de origem.\n");
        return;
    }

    contas[indiceOrigem].saldo -= valor;
    contas[indiceDestino].saldo += valor;
    
    registrarTransacao(&contas[indiceOrigem], "Transferência (Saída)", valor);
    registrarTransacao(&contas[indiceDestino], "Transferência (Entrada)", valor);
    printf("Transferência realizada com sucesso!\n");
}


void sacarDinheiro(struct Conta contas[], int numContas) {
    int numConta, senha;
    float valor;
    printf("Informe o numero da conta: ");
    scanf("%d", &numConta);
    printf("Informe a senha da conta: ");
    scanf("%d", &senha);
    printf("Informe o valor a ser sacado: ");
    scanf("%f", &valor);

    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numConta && contas[i].senha == senha) {
            if (contas[i].saldo >= valor) {
                contas[i].saldo -= valor;
                registrarTransacao(&contas[i], "Saque", valor);
                printf("O saque foi realizado com sucesso!\n");
             
            } else {
                printf("Saldo insuficiente!\n");
            }
            return;
        }
    }
    printf("Conta não encontrada ou senha incorreta!\n");

}

void depositarDinheiro(struct Conta contas[], int numContas) {
    int numConta;
    float valor;
    printf("Informe o numero da conta: ");
    scanf("%d", &numConta);
    printf("Informe valor a ser depositado: ");
    scanf("%f", &valor);

    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numConta) {
            contas[i].saldo += valor;
            registrarTransacao(&contas[i], "Depósito", valor);
            printf("Depósito realizado com sucesso!\n");
            return;
        }
    }
    printf("Conta não encontrada!\n");
}
void exibirExtrato(struct Conta contas[], int numContas) {
    int numConta, senha;
    printf("Informe o numero da conta para o extrato: ");
    scanf("%d", &numConta);
    printf("Informe a senha da conta: ");
    scanf("%d", &senha);
    for (int i = 0; i < numContas; i++) {
        if (contas[i].numeroConta == numConta && contas[i].senha == senha) {
            printf("O extrato da Conta %d - Nome: %s\n", contas[i].numeroConta, contas[i].nome);
            printf("O saldo atual: %.2f\n", contas[i].saldo);
            printf("O histórico de transações:\n");

            if (contas[i].numTransacoes == 0) {
                printf("Nenhuma transação realizada.\n");
            } else {
                for (int j = 0; j < contas[i].numTransacoes; j++) {
                    printf("%s: %.2f em %s\n", contas[i].transacoes[j].tipo, 
                        contas[i].transacoes[j].valor, contas[i].transacoes[j].data);
                }
            }
            return;
        }
    }
    printf("Conta não encontrada ou senha incorreta!\n");

}


Senha criarSenha(char tipo[50], int numero) {
    Senha senha;
    strcpy(senha.tipo, tipo);
    senha.numero = numero;
    return senha;
}


void inicializarFila(Fila* fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

int filaVazia(Fila* fila) {
	return fila->inicio == NULL;
}

void enfileirar(Fila* fila, Senha senha) {
    No* novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro ao alocar memória para a senha.\n");
        return;
    }
    novoNo->senha = senha;
    novoNo->proximo = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novoNo;
        fila->fim = novoNo;
    } else {
        fila->fim->proximo = novoNo;
        fila->fim = novoNo;
    }
}
void carregarSenhas(Fila* filaNormal, Fila* filaPreferencial) {
    FILE* file = fopen(FILENAME_SENHAS, "rb");
    if (!file) {
        printf("Nenhuma senha encontrada. Iniciando com filas vazias.\n");
        return;
    }

   
    int countPreferencial = 0;
    fread(&countPreferencial, sizeof(int), 1, file);
    for (int i = 0; i < countPreferencial; i++) {
        Senha senha;
        fread(&senha, sizeof(Senha), 1, file);
        enfileirar(filaPreferencial, senha);  
    }

    
    int countNormal = 0;
    fread(&countNormal, sizeof(int), 1, file);
    for (int i = 0; i < countNormal; i++) {
        Senha senha;
        fread(&senha, sizeof(Senha), 1, file);
        enfileirar(filaNormal, senha); 
    }

    fclose(file);
    printf("Senhas carregadas com sucesso!\n");
}

Senha desenfileirar(Fila* fila) {
    if (filaVazia(fila)) {
        printf("Erro: fila vazia\n");
        exit(1);
    }
    Senha senha = fila->inicio->senha;
    No* temp = fila->inicio;
    fila->inicio = fila->inicio->proximo;
    free(temp);
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    return senha;
}

void controleSenhas(Fila* normal, Fila* preferencial) {
	printf("Senhas na fila preferencial:\n");
    No* atual = preferencial->inicio;
    while (atual != NULL) {
        printf("A senha %d: O tipo: %s\n", atual->senha.numero, atual->senha.tipo);
        atual = atual->proximo;
    
    }
    printf("Senhas na fila normal:\n");
    atual = normal->inicio;
    while (atual != NULL) {
        printf("A senha %d: O tipo: %s\n", atual->senha.numero, atual->senha.tipo);
        atual = atual->proximo;
    }
}

void excluirSenha(Fila* fila, int numero) {
    if (filaVazia(fila)) {
        printf("A fila vazia, não há senhas para excluir.\n");
        return;
    }

    No* anterior = NULL;
    No* atual = fila->inicio;
    while (atual != NULL && atual->senha.numero != numero) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("A senha %d não encontrada na fila.\n", numero);
        return;
    }

    if (anterior == NULL) {
        fila->inicio = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    if (atual == fila->fim) {
        fila->fim = anterior;
    }

    free(atual);
    printf("Senha %d excluída com sucesso.\n", numero);
}
void pesquisarContaPorCPF(struct Conta contas[], int numContas) {
    char cpf[12];  
    printf("Informe o CPF para pesquisar (11 dígitos): ");
    scanf("%s", cpf);


   
    if (strlen(cpf) != 11) {
        printf("Erro: O CPF deve ter exatamente 11 dígitos.\n");
        return;
    }

   
    for (int i = 0; i < numContas; i++) {
        if (strcmp(contas[i].CPF, cpf) == 0) {
            printf("Conta encontrada:\n");
            printf("O número da conta: %d\n", contas[i].numeroConta);
            printf("O nome: %s\n", contas[i].nome);
            printf("CPF: %s\n", contas[i].CPF);
            printf("O saldo: %.2f\n", contas[i].saldo);
            return;
        }
    }
    printf("Conta não encontrada para o CPF informado.\n");
}

int main() {
    Fila filaNormal, filaPreferencial;
    inicializarFila(&filaNormal);
    inicializarFila(&filaPreferencial);

    int contador = 0;
    int opcao;
    setlocale(LC_ALL, "portuguese");  
    system("color 0B");
	
    
    do {
        
        
		
		printf("============================================\n");
        printf("Bem-vindo ao Banco SIX\n");
        printf("============================================\n\n");
        printf("1. Gerar Senha\n");
        printf("2. Atendimento ao Cliente\n");
        printf("3. Controle de Senha\n");
        printf("4. Excluir a Senha\n");  
        printf("5. Pesquisar Conta por CPF\n"); 
        printf("0. Sair\n");
        printf("Escolha uma opção acima: ");
        scanf("%d", &opcao);
		system("cls");
        switch (opcao) {
            case 1: {
                char tipo[50];
                printf("A senha do cliente é prioritária ou normal?: ");
                scanf("%s", tipo);
                contador++;
                Senha novaSenha = criarSenha(tipo, contador);

                if (strcmp(tipo, "prioritária") == 0) {
                    enfileirar(&filaPreferencial, novaSenha);
                } else {
                    enfileirar(&filaNormal, novaSenha);
                }

                printf("Senha %d para %s gerada com sucesso\n", contador, tipo);
                system("cls");
                break;
            }
            case 2: {
                int escolhaFila;
                printf("Escolha a fila para atendimento:\n");
                printf("1. Preferencial\n");
                printf("2. Normal\n");
                printf("Escolha: ");
                scanf("%d", &escolhaFila);
                Fila* filaSelecionada = (escolhaFila == 1) ? &filaPreferencial : &filaNormal;

                if (filaVazia(filaSelecionada)) {
                    printf("Não há senhas para atendimento na fila %s\n",
                           (escolhaFila == 1) ? "preferencial" : "normal");
                } else {
                    Senha senhaAtendida = desenfileirar(filaSelecionada);

                    printf("Senha %d para %s está sendo atendida\n",
                           senhaAtendida.numero, senhaAtendida.tipo);

                    int subOpcao;
                    do {
                        printf("===========================================\n\n");
					    printf("\nMenu de Atendimento ao Cliente:\n");
                        printf("1. Abrir uma Conta\n");
                        printf("2. Encerrar uma Conta\n");
                        printf("3. Transferência\n");
                        printf("4. Verificar Saldo do Cliente\n");
                        printf("5. Sacar o Dinheiro\n");
                        printf("6. Depositar o Dinheiro\n");
                        printf("7. Extrato bancário\n");
                        printf("0. Voltar ao Menu\n");
                        printf("Escolha uma opção: ");
                        scanf("%d", &subOpcao);
                        printf("============================================\n\n");
						system("cls");
                        switch (subOpcao) {
                            case 1: aberturaConta(contas, &numContas); break;
                            case 2: encerrarConta(contas, &numContas); break;
                            case 3: transferencia(contas, numContas); break;
                            case 4: verificarSaldo(contas, numContas); break;
                            case 5: sacarDinheiro(contas, numContas); break;
                            case 6: depositarDinheiro(contas, numContas); break;
                            case 7: exibirExtrato(contas, numContas); break;
                            case 0: break;
                            default: printf("Opção inválida!\n"); break;
                           
                        }
                    } while (subOpcao != 0);
                }
                break;
            }
            case 3: {
                controleSenhas(&filaNormal, &filaPreferencial);
                break;
            }
             case 4: {  
                int tipoFila;
                printf("Escolha a fila de onde excluir a senha:\n");
                printf("1. Preferencial\n");
                printf("2. Normal\n");
                printf("Escolha: ");
                scanf("%d", &tipoFila);


                int numeroSenha;
                printf("Informe o número da senha a ser excluída: ");
                scanf("%d", &numeroSenha);
             

                if (tipoFila == 1) {
                    excluirSenha(&filaPreferencial, numeroSenha);
                } else if (tipoFila == 2) {
                    excluirSenha(&filaNormal, numeroSenha);
                } else {
                   
                    printf("Opção inválida!\n");
                 
                }
                break;
            }
             case 5: {  
            pesquisarContaPorCPF(contas, numContas);
            break;
        	}
            case 0:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opção inválida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
