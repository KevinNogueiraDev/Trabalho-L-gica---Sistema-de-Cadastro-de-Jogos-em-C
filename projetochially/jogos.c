#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int opcao, quantjogos, total = 0;
    char nomejogos[100][100], genero[100][20], codigo[100][10];
    float preco[100];

    do {
        printf("\n============= MENU =============\n");
        printf("[1] CADASTRAR\n[2] CONSULTAR\n[3] ALTERAR\n[4] EXCLUIR\n[5] FECHAR PROGRAMA\n");
        printf("Digite a opção desejada: ");
        scanf("%d", &opcao);
        getchar();

        system("clear");

        switch (opcao) {

            case 1: {
                printf("Quantos jogos deseja cadastrar? ");
                scanf("%d", &quantjogos);
                getchar();

                if (quantjogos <= 0 || total + quantjogos > 100) {
                    system("clear");
                    printf("Quantidade inválida ou limite excedido!\n");
                    break;
                }

                for (int c = total; c < total + quantjogos; c++) {
                    system("clear");

                    printf("Código do %dº jogo: ", c + 1);
                    fgets(codigo[c], 10, stdin);
                    codigo[c][strcspn(codigo[c], "\n")] = '\0';

                    printf("Nome do jogo: ");
                    fgets(nomejogos[c], 100, stdin);
                    nomejogos[c][strcspn(nomejogos[c], "\n")] = '\0';

                    printf("Preço R$ ");
                    scanf("%f", &preco[c]);
                    getchar();

                    printf("Gênero: ");
                    fgets(genero[c], 20, stdin);
                    genero[c][strcspn(genero[c], "\n")] = '\0';
                }

                total += quantjogos;
                system("clear");
                printf("Cadastro(s) realizado(s) com sucesso!\n");
                break;
            }

            case 2: {
                int opcao2, encontrado = 0;
                char buscador[50];

                if (total == 0) {
                    printf("Nenhum jogo cadastrado!\n");
                    break;
                }

                printf("========== MODOS DE CONSULTA ==========\n");
                printf("[1] Consultar um jogo específico\n");
                printf("[2] Consultar todos\n");
                printf("Escolha: ");
                scanf("%d", &opcao2);
                getchar();

                system("clear");

                if (opcao2 == 1) {
                    printf("Digite o código: ");
                    fgets(buscador, 50, stdin);
                    buscador[strcspn(buscador, "\n")] = '\0';

                    system("clear");

                    for (int c = 0; c < total; c++) {
                        if (strcmp(codigo[c], buscador) == 0) {
                            printf("\nCódigo: %s\nNome: %s\nPreço: R$ %.2f\nGênero: %s\n",
                                   codigo[c], nomejogos[c], preco[c], genero[c]);
                            encontrado = 1;
                            break;
                        }
                    }

                    if (encontrado == 0) {
                        printf("Jogo não encontrado!\n");
                    }

                } else if (opcao2 == 2) {
                    for (int c = 0; c < total; c++) {
                        printf("\nCódigo: %s\nNome: %s\nPreço: R$ %.2f\nGênero: %s\n",
                               codigo[c], nomejogos[c], preco[c], genero[c]);
                    }

                } else {
                    printf("Opção inválida!\n");
                }

                break;
            }

            case 3: {
                char buscador[50];
                int encontrado = 0, opcaoalterar;

                if (total == 0) {
                    printf("Nenhum jogo cadastrado!\n");
                    break;
                }

                printf("Digite o código do jogo que deseja alterar: ");
                fgets(buscador, 50, stdin);
                buscador[strcspn(buscador, "\n")] = '\0';

                for (int c = 0; c < total; c++) {
                    if (strcmp(codigo[c], buscador) == 0) {
                        encontrado = 1;

                        system("clear");

                        printf("\nCódigo: %s\nNome: %s\nPreço: R$ %.2f\nGênero: %s\n",
                               codigo[c], nomejogos[c], preco[c], genero[c]);

                        printf("\n[1] Nome\n[2] Preço\n[3] Gênero\nEscolha: ");
                        scanf("%d", &opcaoalterar);
                        getchar();

                        system("clear");

                        switch (opcaoalterar) {
                            case 1:
                                printf("Novo nome: ");
                                fgets(nomejogos[c], 100, stdin);
                                nomejogos[c][strcspn(nomejogos[c], "\n")] = '\0';
                                printf("Nome alterado com sucesso!\n");
                                break;

                            case 2:
                                printf("Novo preço R$ ");
                                scanf("%f", &preco[c]);
                                getchar();
                                printf("Preço alterado com sucesso!\n");
                                break;

                            case 3:
                                printf("Novo gênero: ");
                                fgets(genero[c], 20, stdin);
                                genero[c][strcspn(genero[c], "\n")] = '\0';
                                printf("Gênero alterado com sucesso!\n");
                                break;

                            default:
                                printf("Opção inválida!\n");
                        }

                        break;
                    }
                }

                if (encontrado == 0) {
                    system("clear");
                    printf("Jogo não encontrado!\n");
                }

                break;
            }

            case 4: {
                int opcao3;

                if (total == 0) {
                    printf("Nenhum jogo cadastrado!\n");
                    break;
                }

                printf("\n[1] Apagar um cadastro específico\n");
                printf("[2] Apagar todos os cadastros\n");
                printf("Escolha: ");
                scanf("%d", &opcao3);
                getchar();

                system("clear");

                if (opcao3 == 1) {
                    char buscador[50], escolha;
                    int encontrado = 0;

                    printf("Código do jogo que deseja apagar: ");
                    fgets(buscador, 50, stdin);
                    buscador[strcspn(buscador, "\n")] = '\0';

                    system("clear");

                    for (int c = 0; c < total; c++) {
                        if (strcmp(codigo[c], buscador) == 0) {
                            encontrado = 1;

                            printf("\nCódigo: %s\nNome: %s\nPreço: R$ %.2f\nGênero: %s\n",
                                   codigo[c], nomejogos[c], preco[c], genero[c]);

                            printf("\nConfirma a exclusão [S/N]? ");
                            scanf(" %c", &escolha);

                            system("clear");

                            if (escolha == 'S' || escolha == 's') {
                                for (int i = c; i < total - 1; i++) {
                                    int p = 0;

                                    while (codigo[i + 1][p] != '\0') {
                                        codigo[i][p] = codigo[i + 1][p];
                                        p++;
                                    }
                                    codigo[i][p] = '\0';

                                    p = 0;
                                    while (nomejogos[i + 1][p] != '\0') {
                                        nomejogos[i][p] = nomejogos[i + 1][p];
                                        p++;
                                    }
                                    nomejogos[i][p] = '\0';

                                    p = 0;
                                    while (genero[i + 1][p] != '\0') {
                                        genero[i][p] = genero[i + 1][p];
                                        p++;
                                    }
                                    genero[i][p] = '\0';

                                    preco[i] = preco[i + 1];
                                }

                                total--;
                                printf("Cadastro excluído com sucesso!\n");

                            } else if (escolha == 'N' || escolha == 'n') {
                                printf("Exclusão cancelada.\n");

                            } else {
                                printf("Opção inválida. Exclusão cancelada.\n");
                            }

                            break;
                        }
                    }

                    if (encontrado == 0) {
                        printf("Jogo não encontrado!\n");
                    }

                } else if (opcao3 == 2) {
                    if (total == 0) {
                        printf("Não há cadastros para excluir!\n");
                    } else {
                        total = 0;
                        printf("Todos os cadastros foram excluídos!\n");
                    }

                } else {
                    printf("Opção inválida!\n");
                }

                break;
            }

            case 5:
                printf("Encerrando o programa, até a próxima...\n");
                break;

            default:
                printf("Digite uma opção válida!\n");
                break;
        }

    } while (opcao != 5);

    return 0;
}