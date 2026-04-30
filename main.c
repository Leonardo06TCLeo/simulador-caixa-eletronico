#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SENHA_CORRETA 1234
#define LIMITE_TENTATIVAS 3
#define LIMITE_SAQUE_DIARIO 2000.00
#define MAX_EXTRATO 100

int main(void)
{
    int senhaDigitada;
    int tentativas = 0;
    int acessoLiberado = 0;
    int opcao;

    double saldo = 1500.00;
    double valor;
    double totalSacadoHoje = 0.00;

    char extrato[MAX_EXTRATO][100];
    int qtdExtrato = 0;

    printf("=====================================\n");
    printf("        BANCO DIGITAL EM C           \n");
    printf("=====================================\n");

    while (tentativas < LIMITE_TENTATIVAS)
    {
        printf("\nDigite sua senha: ");
        scanf("%d", &senhaDigitada);

        if (senhaDigitada == SENHA_CORRETA)
        {
            acessoLiberado = 1;
            break;
        }
        else
        {
            tentativas++;
            printf("Senha incorreta. Tentativas restantes: %d\n", LIMITE_TENTATIVAS - tentativas);
        }
    }

    if (!acessoLiberado)
    {
        printf("\nConta bloqueada por excesso de tentativas.\n");
        return 0;
    }

    do
    {
        printf("\n=====================================\n");
        printf("              MENU PRINCIPAL         \n");
        printf("=====================================\n");
        printf("1 - Consultar saldo\n");
        printf("2 - Depositar\n");
        printf("3 - Sacar\n");
        printf("4 - Transferir\n");
        printf("5 - Ver extrato\n");
        printf("6 - Ver limite diario de saque\n");
        printf("7 - Sair\n");
        printf("=====================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1:
                printf("\nSaldo atual: R$ %.2lf\n", saldo);
                break;

            case 2:
                printf("\nDigite o valor do deposito: R$ ");
                scanf("%lf", &valor);

                if (valor <= 0)
                {
                    printf("Valor invalido. O deposito deve ser maior que zero.\n");
                }
                else
                {
                    saldo += valor;
                    printf("Deposito realizado com sucesso.\n");
                    printf("Novo saldo: R$ %.2lf\n", saldo);

                    if (qtdExtrato < MAX_EXTRATO)
                    {
                        sprintf(extrato[qtdExtrato], "Deposito: +R$ %.2lf", valor);
                        qtdExtrato++;
                    }
                }
                break;

            case 3:
            {
                int notas100, notas50, notas20, notas10;
                int valorInteiro;

                printf("\nDigite o valor do saque: R$ ");
                scanf("%lf", &valor);

                valorInteiro = (int) valor;

                if (valor <= 0)
                {
                    printf("Valor invalido. O saque deve ser maior que zero.\n");
                }
                else if (valor > saldo)
                {
                    printf("Saldo insuficiente.\n");
                }
                else if (totalSacadoHoje + valor > LIMITE_SAQUE_DIARIO)
                {
                    printf("Limite diario de saque excedido.\n");
                    printf("Limite diario: R$ %.2lf\n", LIMITE_SAQUE_DIARIO);
                    printf("Total ja sacado hoje: R$ %.2lf\n", totalSacadoHoje);
                }
                else if (valor != valorInteiro)
                {
                    printf("O caixa nao realiza saque com centavos.\n");
                }
                else if (valorInteiro % 10 != 0)
                {
                    printf("O valor do saque deve ser multiplo de 10.\n");
                }
                else
                {
                    saldo -= valor;
                    totalSacadoHoje += valor;

                    notas100 = valorInteiro / 100;
                    valorInteiro %= 100;

                    notas50 = valorInteiro / 50;
                    valorInteiro %= 50;

                    notas20 = valorInteiro / 20;
                    valorInteiro %= 20;

                    notas10 = valorInteiro / 10;

                    printf("\nSaque realizado com sucesso.\n");
                    printf("Notas entregues:\n");

                    if (notas100 > 0)
                        printf("%d nota(s) de R$ 100\n", notas100);

                    if (notas50 > 0)
                        printf("%d nota(s) de R$ 50\n", notas50);

                    if (notas20 > 0)
                        printf("%d nota(s) de R$ 20\n", notas20);

                    if (notas10 > 0)
                        printf("%d nota(s) de R$ 10\n", notas10);

                    printf("Novo saldo: R$ %.2lf\n", saldo);

                    if (qtdExtrato < MAX_EXTRATO)
                    {
                        sprintf(extrato[qtdExtrato], "Saque: -R$ %.2lf", valor);
                        qtdExtrato++;
                    }
                }

                break;
            }

            case 4:
            {
                int contaDestino;

                printf("\nDigite o numero da conta de destino: ");
                scanf("%d", &contaDestino);

                printf("Digite o valor da transferencia: R$ ");
                scanf("%lf", &valor);

                if (contaDestino <= 0)
                {
                    printf("Conta de destino invalida.\n");
                }
                else if (valor <= 0)
                {
                    printf("Valor invalido para transferencia.\n");
                }
                else if (valor > saldo)
                {
                    printf("Saldo insuficiente para transferencia.\n");
                }
                else
                {
                    saldo -= valor;

                    printf("\nTransferencia realizada com sucesso.\n");
                    printf("Conta destino: %d\n", contaDestino);
                    printf("Valor transferido: R$ %.2lf\n", valor);
                    printf("Novo saldo: R$ %.2lf\n", saldo);

                    if (qtdExtrato < MAX_EXTRATO)
                    {
                        sprintf(extrato[qtdExtrato], "Transferencia para conta %d: -R$ %.2lf", contaDestino, valor);
                        qtdExtrato++;
                    }
                }

                break;
            }

            case 5:
                printf("\n============= EXTRATO =============\n");

                if (qtdExtrato == 0)
                {
                    printf("Nenhuma operacao realizada.\n");
                }
                else
                {
                    for (int i = 0; i < qtdExtrato; i++)
                    {
                        printf("%d - %s\n", i + 1, extrato[i]);
                    }
                }

                printf("Saldo atual: R$ %.2lf\n", saldo);
                printf("===================================\n");
                break;

            case 6:
                printf("\nLimite diario de saque: R$ %.2lf\n", LIMITE_SAQUE_DIARIO);
                printf("Total sacado hoje: R$ %.2lf\n", totalSacadoHoje);
                printf("Limite restante: R$ %.2lf\n", LIMITE_SAQUE_DIARIO - totalSacadoHoje);
                break;

            case 7:
                printf("\nEncerrando atendimento...\n");
                printf("Obrigado por utilizar o Banco Digital em C.\n");
                break;

            default:
                printf("\nOpcao invalida. Escolha uma opcao de 1 a 7.\n");
                break;
        }

    } while (opcao != 7);

    return 0;
}