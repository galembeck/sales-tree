#include <stdio.h>
#include <stdlib.h>

#include <string.h>
#include <ctype.h>

#include <time.h>

#include <locale.h>



#include "LIBRARY.h"



#define max_user_char 100



int idAlreadyExists(TreeNode* father, int id) {
    if (father == NULL) {
        return 0;
    }

    if (id == father->sale.id) {
        return 1;
    }

    if (id < father->sale.id) {
        return idAlreadyExists(father->left, id);
    }
    else {
        return idAlreadyExists(father->right, id);
    }
}

int generateUniqueId(Tree* tree) {
    int id;

    do {
        id = 1000 + rand() % 9000;
    } while (idAlreadyExists(tree->root, id));

    return id;
}



int registrationAlreadyExists(TreeNode* father, char* seller_registration) {
    if (father == NULL) {
        return 0;
    }

    if (strcmp(father->sale.seller_registration, seller_registration) == 0) {
        return 1;
    }

    return registrationAlreadyExists(father->left, seller_registration) ||
		registrationAlreadyExists(father->right, seller_registration);
}

void generateSellerRegistration(Tree* tree, char* seller_registration) {
    char registration[max_registration_char];
    int number;

    do {
        number = rand() % 1000;
        sprintf(registration, "V%03d", number);
	} while (registrationAlreadyExists(tree->root, registration));

    strcpy(seller_registration, registration);
}


void companyShowcase();

void loginInformation();
void loginPage();

int optionsMenu();

void registerNewSale(Tree* tree);
void listAllSales(Tree* tree);
void searchBySeller(Tree* tree);
void displaySystemStatistics(Tree* tree);
void listSalesByValue(Tree* tree);
void removeExistingSale(Tree* tree);



int main() {
	setlocale(LC_ALL, "portuguese");

    srand(time(NULL));

    Tree* salesTree = createTree();

	int selected_option;

    loginPage();

    do {
        system("cls");

        selected_option = optionsMenu();

        switch (selected_option) {
        case 1:
            registerNewSale(salesTree);

            break;
        case 2:
            listAllSales(salesTree);

            break;
        case 3:
            searchBySeller(salesTree);

            break;
        case 4:
            listSalesByValue(salesTree);

            break;
        case 5:
            displaySystemStatistics(salesTree);

            break;
        case 6:
            removeExistingSale(salesTree);

            break;
        case 7:
            system("cls");

            companyShowcase();

            printf("\n Obrigado por utilizar os serviços da \"Sales Tree\"!\n\n");

            break;
        default:
            printf("\n A opção inserida é inválida, tente novamente!\n\n");

            system("cls");
            break;
        }
    } while (selected_option != 7);

    free(salesTree);

	system("pause");
	return 0;
}



void companyShowcase() {
    printf("\n                  ______________________");
    printf("\n                 /\\  ________  ________ \\");
    printf("\n                /  \\ \\______/\\ \\______/\\ \\");
    printf("\n               / /\\ \\ \\  / /\\ \\ \\  / /\\ \\ \\");
    printf("\n              / / /\\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\");
    printf("\n             / / /\\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\");
    printf("\n            / /_/____\\ \\  ________  ________ \\");
    printf("\n           /  \\ \\____/  \\ \\______/\\ \\______/\\ \\");
    printf("\n          / /\\ \\ \\  / /\\ \\ \\  / /\\ \\ \\  / /\\ \\ \\");
    printf("\n         / / /\\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\");
    printf("\n        / / /__\\ \\/ / /__\\ \\ \\/_/__\\_\\ \\/_/__\\_\\ \\");
    printf("\n       / /_/___ \\  /_/____\\ \\_____________________\\");
    printf("\n       \\ \\ \\____/  \\ \\____/ / _______   _______   /");
    printf("\n        \\ \\ \\  / /\\ \\ \\  / / /\\ \\  / / /\\ \\  / / /");
    printf("\n         \\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\/ / /");
    printf("\n          \\ \\/ / /__\\ \\/ / /__\\_\\/ / /__\\_\\/ / /");
    printf("\n           \\  /_/____\\  / /______\\/ /______\\/ /");
    printf("\n            \\ \\ \\____/ / ________  ________  /");
    printf("\n             \\ \\ \\  / / /\\ \\  / / /\\ \\  / / /");
    printf("\n              \\ \\ \\/ / /\\ \\ \\/ / /\\ \\ \\/ / /");
    printf("\n               \\ \\/ / /__\\_\\/ / /__\\_\\/ / /");
    printf("\n                \\  / /______\\/ /______\\/ /");
    printf("\n                 \\/_____________________/");

    printf("\n\n    \"Sales Tree | Sales Analysis & Organization System\"\n\n");
}



void loginInformation() {
    companyShowcase();

    printf("\n Olá! Seja bem-vindo ao sistema de organização e análise de dados de vendas.");

    printf("\n\n Para acessar o painel de controle da \"Sales Tree\", você deve utilizar o usuário a senha correta.");
    printf("\n Há, ao total, apenas 3 tentativas para efetuar corretamente o login (após, o processo é cancelado).");

    printf("\n\n Informe, nos campos abaixo, o \"usuário\" e a \"senha\" corretos para acessar o painel.\n");
}

void loginPage() {
    char user[max_user_char];

    int password, trys = 0;

    do {
        loginInformation();

        printf("\n º Usuário: ");
        fflush(stdin);
        gets(user);

        printf(" º Senha: ");
        scanf("%d", &password);

        printf("\n Carregando");

        printf(" .");
        printf(" .");
        printf(" .\n\n");

        if ((strcmp(user, "admin@salestree.com") != 0) || (password != 1234)) {
            trys++;

            printf("\n Usuário e/ou senha incorreto(s)! Restam-lhe %d tentativas...\n\n", 3 - trys);

            system("pause");
            system("cls");
        }

        if (trys == 3) {
            companyShowcase();

            printf("\n Que pena! Sua tentativas de login se esgotaram :(");
            printf("\n Parece que você não conseguiu acessar o painel de controle...\n");

            exit(0);
        }
    } while ((strcmp(user, "admin@salestree.com") != 0) || (password != 1234));

    system("cls");
}



int optionsMenu() {
    int selected_option;

    companyShowcase();

    printf("\n Olá! Seja bem-vindo ao sistema de organização e análise de dados de vendas.");

    printf("\n\n Abaixo, estão listadas todas as opções disponíveis para serem executadas em nosso sistema.");
    printf("\n Escolha, dentre as opções listadas abaixo (1-7), uma para ser executada a seguir.\n");

    printf("\n º Opção 1: Registrar uma nova venda;");
    printf("\n º Opção 2: Listar todas as vendas;");
    printf("\n º Opção 3: Buscar vendas de um determinado vendedor;");
    printf("\n º Opção 4: Listar vendas acima/abaixo de um valor específico;");
    printf("\n º Opção 5: Exibir/conferir estatísticas;");
    printf("\n º Opção 6: Excluir uma venda;");
    printf("\n º Opção 7: Sair;");

    printf("\n\n Opção: ");
    scanf("%d", &selected_option);

    return selected_option;
}



void registerNewSale(Tree* tree) {
    Sale new_sale;

    char temporary_name[100];

    char inclusion_confirmation;

    system("cls");

    printf("\n Para incluir/registrar uma nova venda no sistema, será necessário preencher algumas informações...");
    printf("\n\n Dentre as informações necessárias, informe, abaixo, os seguintes dados:");
    printf("\n º ID (automático - preenchido pelo sistema);");
    printf("\n º Nome do cliente (máx. 50 caracteres);");
    printf("\n º Nome do vendedor (máx. 50 caracteres);");
	printf("\n º Matrícula do vendedor (automática - preenchido pelo sistema);");
    printf("\n º Data da transação (DD MM AAAA);");
    printf("\n º Valor da transação (R$ XXX,XX);");

    new_sale.id = generateUniqueId(tree);
    printf("\n\n ID (automático): %4d", new_sale.id);
    printf("\n  * OBS: Em nosso sistema, o ID da venda é gerado de forma AUTOMÁTICA para evitar duplicações.");

	do {
        printf("\n\n Nome do cliente (máx. 50 caracteres): ");
        fflush(stdin);
        fgets(temporary_name, sizeof(temporary_name), stdin); // TODO: Perguntar para a professora a correção que ela havia passado sobre isso no primeiro projeto
        temporary_name[strcspn(temporary_name, "\n")] = 0;

        if (strlen(temporary_name) > max_name_char - 1) {
            printf("\n Ops... o nome do cliente deve ter no máximo 50 caracteres!");
        } else if (strlen(temporary_name) == 0) {
            printf("\n Ops... o nome do cliente não pode ser vazio!");
        } else {
            int i, new_word = 1;

            for (i = 0; temporary_name[i] != '\0'; i++) {
                if (temporary_name[i] == ' ') {
                    new_word = 1;
                } else {
                    if (new_word) {
                        temporary_name[i] = toupper(temporary_name[i]);
                        new_word = 0;
                    } else {
                        temporary_name[i] = tolower(temporary_name[i]);
                    }
                }
            }

            strcpy(new_sale.client_name, temporary_name);
            break;
        }
	} while (1);

    do {
        printf(" Nome do vendedor (máx. 50 caracteres): ");
        fflush(stdin);
        fgets(temporary_name, sizeof(temporary_name), stdin); // TODO: Perguntar para a professora a correção que ela havia passado sobre isso no primeiro projeto
        temporary_name[strcspn(temporary_name, "\n")] = 0;

        if (strlen(temporary_name) > max_name_char - 1) {
            printf("\n Ops... o nome do vendedor deve ter no máximo 50 caracteres!\n\n");
        } else if (strlen(temporary_name) == 0) {
            printf("\n Ops... o nome do vendedor não pode ser vazio!\n\n");
        } else {
            int i, new_word = 1;

            for (i = 0; temporary_name[i] != '\0'; i++) {
                if (temporary_name[i] == ' ') {
                    new_word = 1;
                } else {
                    if (new_word) {
                        temporary_name[i] = toupper(temporary_name[i]);
                        new_word = 0;
                    } else {
                        temporary_name[i] = tolower(temporary_name[i]);
                    }
                }
            }

            strcpy(new_sale.seller_name, temporary_name);
            break;
        }
	} while (1);

    new_sale.seller_registration[0] = '\0';
    findSellerRegistration(tree->root, new_sale.seller_name, new_sale.seller_registration);

    if (strlen(new_sale.seller_registration) == 0) {
        generateSellerRegistration(tree, new_sale.seller_registration);
        printf("\n Matrícula do vendedor (nova - automática): %s\n", new_sale.seller_registration);
        printf("  * OBS: Em nosso sistema, a matrícula do vendedor é gerada de forma AUTOMÁTICA.\n\n");
    } else {
        printf("\n Matrícula do vendedor (existente): %s\n", new_sale.seller_registration);
        printf("  * OBS: Vendedores já registrados com alguma venda em nosso sistema recebem a mesma matrícula.\n\n");
    }

    printf(" Data da transação (DD MM AAAA): ");
    scanf("%d %d %d", &new_sale.transaction_date.day, &new_sale.transaction_date.month, &new_sale.transaction_date.year);

	printf(" Valor da transação (R$ XXX,XX): R$ ");
	scanf("%f", &new_sale.transaction_value);

    system("cls");

    printf("\n Ao término do preenchimento dos dados solicitados, confirme o registro da seguinte venda no sistema:");

    printf("\n\n º ID (automático): %d", new_sale.id);
    printf("\n º Nome do cliente: %s", new_sale.client_name);
    printf("\n º Nome do vendedor: %s", new_sale.seller_name);
    printf("\n º Matrícula do vendedor (automática): %s", new_sale.seller_registration);
    printf("\n º Data da transação (DD MM AAAA): %02d/%02d/%04d", new_sale.transaction_date.day, new_sale.transaction_date.month, new_sale.transaction_date.year);
    printf("\n º Valor da transação: R$ %.2f", new_sale.transaction_value);

	printf("\n\n Deseja confirmar a inserção e/ou registro desta venda no sistema? (S/N): ");

    do {
        fflush(stdin);
        inclusion_confirmation = getchar();
    } while (toupper(inclusion_confirmation) != 'S' && toupper(inclusion_confirmation) != 'N');

    if (toupper(inclusion_confirmation) == 'S') {
        insertIntoTree(tree, new_sale);
        printf("\n Venda inserida/registrada no sistema com sucesso!\n");
    }
    else {
        printf("\n O registro da venda no sistema foi cancelado pelo usuário!\n");
    }

    printf("\n");
    system("pause");
}



void listAllSales(Tree* tree) {
    int selected_option;

    do {
        system("cls");

        companyShowcase();

        printf("\n Neste painel, é possível listar todas as vendas registradas no sistema em duas ordens possíveis.");

		printf("\n\n Para tal, escolha, abaixo, uma das opções de listagem disponíveis:");
		printf("\n º Opção 1: Listar todas as vendas em ordem crescente (do menor ID para o maior ID);");
		printf("\n º Opção 2: Listar todas as vendas em ordem decrescente (do maior ID para o menor ID);");

        printf("\n\n º Opção 0: Voltar (menu principal);");

        printf("\n\n Opção: ");
        scanf("%d", &selected_option);

        system("cls");

        switch (selected_option) {
            case 1: {
                if (isTreeEmpty(tree)) {
                    printf("\n Nenhuma venda foi registrada no sistema! Tente novamente mais tarde...\n");
                }
                else {
                    printf("\n Abaixo, estão listadas todas as vendas registradas no sistema, em ordem CRESCENTE (menor para o maior ID).");

                    printf("\n\n %-4s | %-30s | %-7s | %-30s | %-17s | %-10s\n\n", "ID", "Vendedor", "Matrícula", "Cliente", "Data da transação", "Valor (R$)");

                    listInAscentOrder(tree->root);
                }

                printf("\n");
                system("pause");
                break;
            }
            case 2: {
                if (isTreeEmpty(tree)) {
                    printf("\n Nenhuma venda foi registrada no sistema! Tente novamente mais tarde...\n");
                }
                else {
                    printf("\n Abaixo, estão listadas todas as vendas registradas no sistema, em ordem DECRESCENTE (maior para o menor ID).");

                    printf("\n\n %-4s | %-30s | %-7s | %-30s | %-17s | %-10s\n\n", "ID", "Vendedor", "Matrícula", "Cliente", "Data da transação", "Valor (R$)");

                    listInDescendingOrder(tree->root);
                }

                printf("\n");
                system("pause");
                break;
			}
            case 0:
                printf("\n Retornando ao menu principal...\n");

                break;
            default:
                printf("\n Opção inválida! Tente novamente...\n");

                break;
        }
    } while (selected_option != 0);
}



void searchBySeller(Tree* tree) {
    int selected_option;

    char name[max_name_char], registration[5];
    int total_found = 0;

    do {
        system("cls");

        companyShowcase();

        printf("\n Neste painel, é possível buscar por vendedores que realizaram alguma venda em nosso sistema.");

		printf("\n\n Para tal, selecione, abaixo, a opção desejada para buscar por um vendedor:");
		printf("\n º Opção 1: Buscar através do nome de um vendedor;");
		printf("\n º Opção 2: Buscar através da matrícula do vendedor;");

        printf("\n\n º Opção 0: Voltar (menu principal);");

        printf("\n\n Opção: ");
        scanf("%d", &selected_option);

        system("cls");

        switch (selected_option) {
            case 1: {
                printf("\n Para buscar as vendas de um vendedor no sistema através do nome, siga a instrução abaixo:");

                printf("\n\n Informe o nome no vendedor: ");
                fflush(stdin);
                fgets(name, max_name_char, stdin);
                name[strcspn(name, "\n")] = 0;

                int i, new_word = 1;

                for (i = 0; name[i] != '\0'; i++) {
                    if (name[i] == ' ') {
                        new_word = 1;
                    } else {
                        if (new_word) {
                            name[i] = toupper(name[i]);
                            new_word = 0;
                        } else {
                            name[i] = tolower(name[i]);
                        }
                    }
                }

                printf("\n Abaixo, estão listadas todas as vendas registradas no sistema para o vendedor de nome \"%s\".", name);

                printf("\n\n %-4s | %-30s | %-17s | %-10s\n\n", "ID", "Cliente", "Data da transação", "Valor");

                total_found = searchBySellerName(tree->root, name);

                if (total_found == 0) {
                    printf("\n Nenhuma venda foi encontrada/registrada para o vendedor em nosso sistema.");
                    printf("\n * Verifique se o nome foi inserido corretamente ou se o vendedor possui vendas registradas...\n");
                }

                printf("\n");
                system("pause");
                break;
            }
            case 2: {
                printf("\n Para buscar as vendas de um vendedor no sistema através de sua matrícula, siga a instrução abaixo:");

                printf("\n\n Informe a matrícula no vendedor: ");
                fflush(stdin);
                fgets(registration, max_registration_char, stdin);
                registration[strcspn(registration, "\n")] = 0;

                registration[0] = toupper(registration[0]);

                printf("\n Abaixo, estão listadas todas as vendas registradas no sistema para o vendedor de matrícula \"%s\".", registration);

                printf("\n\n %-4s | %-30s | %-17s | %-10s\n\n", "ID", "Cliente", "Data da transação", "Valor");

                total_found = searchBySellerRegistration(tree->root, registration);

                if (total_found == 0) {
                    printf("\n Nenhuma venda foi encontrada/registrada para o vendedor em nosso sistema.");
                    printf("\n * Verifique se a matrícula foi inserida corretamente ou se o vendedor possui vendas registradas...\n");
                }

                printf("\n");
                system("pause");
                break;
            }
            case 0:
                printf("\n Retornando ao menu principal...\n");

                break;
            default:
                printf("\n Opção inválida! Tente novamente...\n");

                break;
        }
    } while (selected_option != 0);
}



void displaySystemStatistics(Tree* tree) {
    system("cls");

    companyShowcase();

    printf("\n Abaixo, confira as estatísticas de sua companhia em nosso sistema.");
    printf("\n\n Entre os dados disponíveis, estão:");
    printf("\n º Total de vendas;");
    printf("\n º Faturamento total (R$);");

    showStatistics(tree->root);

    printf("\n");
    system("pause");
}



void listSalesByValue(Tree* tree) {
    float comparative_value;

    int selected_option;

    do {
        system("cls");

        companyShowcase();

        printf("\n Neste painel, é possível listar as vendas registradas em nosso sistema com base em um valor específico.");

        printf("\n\n Primeiramente, você deve informar um valor de comparação para a listagem.");
        printf("\n Em seguida, você poderá escolher entre as vendas registradas com valores ACIMA ou ABAIXO do especificado.");

        printf("\n\n Informe o valor (comparativo): ");
        scanf("%f", &comparative_value);

		printf("\n Agora, selecione, abaixo, a opção desejada para listagem das vendas registradas no sistema:");
		printf("\n º Opção 1: Listar vendas ACIMA de \"R$ %.2f\";", comparative_value);
		printf("\n º Opção 2: Listar vendas ABAIXO de \"R$ %.2f\";", comparative_value);

        printf("\n\n º Opção 0: Voltar (menu principal);");

        printf("\n\n Opção: ");
        scanf("%d", &selected_option);

        system("cls");

        switch (selected_option) {
            case 1: {
                if (isTreeEmpty(tree)) {
                    printf("\n Nenhuma venda foi registrada no sistema! Tente novamente mais tarde...\n");
                }
                else {
                    printf("\n Abaixo, estão listadas todas as vendas registradas no sistema, ACIMA do valor de \"R$ %.2f\" informado.", comparative_value);

                    printf("\n\n %-4s | %-30s | %-7s | %-30s | %-17s | %-10s\n\n", "ID", "Vendedor", "Matrícula", "Cliente", "Data da transação", "Valor (R$)");

                    listSalesAbove(tree->root, comparative_value);
                }

                printf("\n");
                system("pause");
                break;
            }
            case 2: {
                if (isTreeEmpty(tree)) {
                    printf("\n Nenhuma venda foi registrada no sistema! Tente novamente mais tarde...\n");
                }
                else {
                    printf("\n Abaixo, estão listadas todas as vendas registradas no sistema, ABAIXO do valor de \"R$ %.2f\" informado.", comparative_value);

                    printf("\n\n %-4s | %-30s | %-7s | %-30s | %-17s | %-10s\n\n", "ID", "Vendedor", "Matrícula", "Cliente", "Data da transação", "Valor (R$)");

                    listSalesBelow(tree->root, comparative_value);
                }

                printf("\n");
                system("pause");
                break;
			}
            case 0:
                printf("\n Retornando ao menu principal...\n");

                break;
            default:
                printf("\n Opção inválida! Tente novamente...\n");

                break;
        }
    } while (selected_option != 0);
}



void removeExistingSale(Tree* tree) {
    int sale_id;

    system("cls");

    companyShowcase();

    printf("\n Através desta opção, é possível, em caso de algum problema, remover uma venda registrada anteriormente no sistema.");

    if (isTreeEmpty(tree)) {
        printf("\n\n Não é possível prosseguir, pois nenhuma venda foi registrada no sistema até o momento.\n");
    } else {
        printf("\n\n Para isso, abaixo, informe o ID da venda a qual deve ser excluída.");
        printf("\n º ID: ");
        scanf("%d", &sale_id);

        tree = removeSale(tree, sale_id);

        printf("\n A venda de ID \"%d\" registrada no sistema foi excluída com sucesso!\n", sale_id);
    }

    printf("\n");
    system("pause");
}
