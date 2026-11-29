#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "estoque.h"
#include "pedido.h"
#include "receita.h"



void exibirStatusEstoque(int status) {
    switch (status) {
        case SUCESSO: printf(" Operacao realizada com sucesso!\n"); break;
        case CODIGO_EXISTENTE: printf(" Erro: Ja existe um ingrediente com esse codigo.\n"); break;
        case CODIGO_INEXISTENTE: printf(" Erro: Codigo nao encontrado.\n"); break;
        case INGREDIENTE_EXISTENTE: printf(" Erro: Ingrediente ja cadastrado.\n"); break;
        case ESTOQUE_POUCO: printf(" Erro: Quantidade insuficiente no estoque.\n"); break;
        case UNIDADE_INVALIDA: printf("Erro: Unidade de medida invalida.\n"); break;
        default: printf(" Erro na operacao (Codigo: %d).\n", status); break;
    }
}


void telaCadastrarIngrediente() {
    char nome[64];
    unsigned codigo;
    int unidade;
    float qtd_min, custo;

    printf("\n CADASTRAR INGREDIENTE \n");
    printf("Codigo numerico: ");
    scanf("%u", &codigo);
    printf("Nome: ");
    scanf(" %[^\n]", nome);
    printf("Unidade (0-Kg, 1-Litros, 2-mL, 3-Unidade): ");
    scanf("%d", &unidade);
    printf("Quantidade minima no estoque: ");
    scanf("%f", &qtd_min);
    printf("Custo unitario (R$): ");
    scanf("%f", &custo);

    int res = ingrediente_adicionar(nome, codigo, unidade, qtd_min, custo);
    exibirStatusEstoque(res);
}

void telaConsultarEstoque() {
    unsigned codigo;
    printf("\nDigite o codigo do ingrediente: ");
    scanf("%u", &codigo);

   
    ingrediente_t *ing = ingrediente_checar(codigo);

    if (ing == NULL) {
        printf(" Erro: Ingrediente/Codigo inexistente!\n");
        return;
    }

   
    
    const char *unidades[] = {"Kg", "L", "mL", "Un"};
    const char *un = (ing->unidade_de_medida >= 0 && ing->unidade_de_medida <= 3)
        ? unidades[ing->unidade_de_medida] : "?";

    printf("Cod: %u | %s | Qtd: %.2f %s (Min: %.2f) | Custo: R$ %.2f\n")
           ing->codigo,
           ing->nome,
           ing->quantidade,
           ing->quatidade_minima,
           ing->custo_unitario);
}



void telaMovimentarEstoque() {
    int acao;
    float codigo, quantidade;

    printf("\n MOVIMENTAR ESTOQUE \n");
    printf("1. Adicionar quantidade ao estoque\n");
    printf("2. Remover quantidade do estoque\n");
    printf("Escolha: ");
    scanf("%d", &acao);

    printf("Codigo do ingrediente: ");
    scanf("%f", &codigo);
    printf("Quantidade: ");
    scanf("%f", &quantidade);

    int res;
    if (acao == 1) {
        res = estoque_adicionar(codigo, quantidade);
        exibirStatusEstoque(res);
    } else if (acao == 2) {
        res = estoque_remover(codigo, quantidade);
        exibirStatusEstoque(res);
    } else {
        printf("Opcao invalida!\n");
    }
}







int main() {
    int opcao;
    estoque_iniciar(NULL);
    receita_iniciar(NULL, 0);
    struct cliente *lista_clientes = NULL;
    struct pedido *lista_pedidos = NULL;

    do {
        printf("\nMENU DE OPCOES\n");
        printf("1. Cadastrar receita\n");
        printf("2. Listar receitas\n");
        printf("3. Buscar, alterar ou remover receitas\n");
        printf("4. Cadastrar ingrediente\n");
        printf("5. Consultar estoque\n");
        printf("6. Adicionar ou remover ingredientes do estoque\n");
        printf("7. Cadastrar cliente\n");
        printf("8. Listar, buscar ou alterar clientes\n");
        printf("9. Remover cliente\n");
        printf("10. Registrar pedido\n");
        printf("11. Consultar pedidos\n");
        printf("12. Atualizar ou cancelar pedido\n");
        printf("13. Gerar relatorio\n");                                                                                                                         
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        
        
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite apenas numeros.\n");
            while (getchar() != '\n'); 
            continue;
        }
        switch (opcao) {
            case 1: {
                char nome[128];
                unsigned codigo, ing_codigo;
                int categoria, add_mais;
                float preco, ing_qtd;

                printf("Codigo da receita: ");
                scanf("%u", &codigo);
                getchar();

                printf("Nome da receita: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';

                printf("Categoria (0-Massa, 1-Salada, 2-Sobremesa, 3-Bebidas, 4-Salgado, 5-Carne, 6-Frango): ");
                scanf("%d", &categoria);

                printf("Preco: ");
                scanf("%f", &preco);

                int status = receita_adicionar(nome, codigo, categoria, preco);
                if (status != SUCESSO) {
                    printf("Erro ao cadastrar receita (codigo %d).\n", status);
                    break;
                }

    
                do {
                    printf("Codigo do ingrediente: ");
                    scanf("%u", &ing_codigo);
                    printf("Quantidade necessaria: ");
                    scanf("%f", &ing_qtd);

                    status = receita_adicionar_ingrediente(codigo, ing_codigo, ing_qtd);
                    if (status != SUCESSO) {
                        printf("Erro ao adicionar ingrediente (codigo %d).\n", status);
                    }

                    printf("Adicionar outro ingrediente? (1-Sim / 0-Nao): ");
                    scanf("%d", &add_mais);
                } while (add_mais == 1);

                printf("Receita cadastrada!\n");
                break;
            }

            case 2: {
                receita_t lista[512];
    
                int total = receita_listar(lista, 512, NOME, CRESCENTE);

                if (total < 0) {
                    printf("Erro ao listar receitas.\n");
                    break;
                }

                for (int i = 0; i < total; i++) {
                    printf("[%u] %s - R$ %.2f (Cat: %d)\n",
                        lista[i].codigo, lista[i].nome, lista[i].preco, lista[i].categoria);
                }
                break;
            }
            case 3: {
                int sub;
                printf("\n1. Buscar por nome\n2. Editar receita\n3. Remover receita\nOpcao: ");
                scanf("%d", &sub);
                getchar();

                if (sub == 1) {
                    char termo[128];
                    receita_t resultados[512];
                    printf("Nome para buscar: ");
                    fgets(termo, sizeof(termo), stdin);
                    termo[strcspn(termo, "\n")] = '\0';

                    int encontrados = receita_procurar(NOME, resultados, termo);
                    for (int i = 0; i < encontrados; i++) {
                        printf("[%u] %s - R$ %.2f\n", resultados[i].codigo, resultados[i].nome, resultados[i].preco);
                    }
                } 
                else if (sub == 2) {
                    unsigned codigo;
                    char novo_nome[128];
                    float novo_preco;
                    int nova_cat;

                    printf("Codigo da receita a editar: ");
                    scanf("%u", &codigo);
                    getchar();

                    printf("Novo nome: ");
                    fgets(novo_nome, sizeof(novo_nome), stdin);
                    novo_nome[strcspn(novo_nome, "\n")] = '\0';

                    printf("Novo preco: ");
                    scanf("%f", &novo_preco);

                    printf("Nova categoria: ");
                    scanf("%d", &nova_cat);

                    receita_editar(NOME, codigo, novo_nome);
                    receita_editar(PRECO, codigo, novo_preco);
                    receita_editar(CATEGORIA, codigo, nova_cat);
                } 
                else if (sub == 3) {
                    unsigned codigo;
                    printf("Codigo da receita a remover: ");
                    scanf("%u", &codigo);
                    receita_remover(codigo);
                }
                break;
            }
              
                                                                      

            case 4:
                printf("\n Voce escolheu  Cadastrar ingrediente \n");
                telaCadastrarIngrediente();
                break;
            case 5:
                printf("\n Voce escolheu Consultar estoque...");
                telaConsultarEstoque();
                break;
                
            case 6:
                printf("\n Voce escolheu adicionar ou remover ingredientes do estoque\n");
                telaMovimentarEstoque();
                break;
            case 7: 
                cadastrar_cliente_direto(&lista_clientes);
                break;

            case 8: { 
                int sub, cod;
                char nome_busca[50];
                printf("\n1. Listar por codigo\n2. Listar por nome\n3. Buscar por nome\n4. Alterar cliente\nEscolha: ");
                scanf("%d", &sub);
                getchar();

                if (sub == 1) {
                  ordenar_cliente_por_codigo(lista_clientes);
                  for (int i = 0; i < k; i++)
                    printf("Cod: %d | Nome: %s | Tel: %d\n", lista_clientes[i].codigo, lista_clientes[i].nome, lista_clientes[i].telefone);} 
                else if (sub == 2) {
                    ordenar_cliente_por_nome(lista_clientes);
                    for (int i = 0; i < k; i++)
                       printf("Cod: %d | Nome: %s | Tel: %d\n", lista_clientes[i].codigo, lista_clientes[i].nome, lista_clientes[i].telefone);} 
                else if (sub == 3) {
                    printf("Digite o nome para buscar: ");
                    fgets(nome_busca, sizeof(nome_busca), stdin);
                    nome_busca[strcspn(nome_busca, "\n")] = '\0';
                    buscar_cliente_por_nome(lista_clientes, nome_busca);}
                else if (sub == 4) {
                    printf("Digite o codigo do cliente a alterar: ");
                    scanf("%d", &cod);
                    getchar();
                    alterar_cliente(lista_pedidos, lista_clientes, cod);}
                
    
                break;
            }
                

            case 9: { 
                int cod;
                printf("Digite o codigo do cliente para remover: ");
                scanf("%d", &cod);
                getchar();
                remover_cliente(&lista_clientes, cod);
                break; }


            case 10: 
                adicionar_pedido(&lista_pedidos, &lista_clientes);
                break;

            case 11: { 
                int sub, cod;
                char nome_busca[50], data_busca[12];
                printf("\n1. Buscar por codigo\n2. Buscar por cliente e data\n3. Listar por codigo\n4. Listar por preco\nEscolha: ");
                scanf("%d", &sub);
                getchar();

                if (sub == 1) {
                    printf("Digite o codigo do pedido: ");
                    scanf("%d", &cod);
                    getchar();
                    buscar_pedido_por_codigo(lista_pedidos, cod); } 
                else if (sub == 2) {
                    printf("Nome do cliente: ");
                    fgets(nome_busca, sizeof(nome_busca), stdin);
                    nome_busca[strcspn(nome_busca, "\n")] = '\0';
                    printf("Data (dd/mm/aaaa): ");
                    fgets(data_busca, sizeof(data_busca), stdin);
                    data_busca[strcspn(data_busca, "\n")] = '\0';
                    buscar_pedido_por_nome_do_cliente(lista_pedidos, nome_busca, data_busca); } 
                else if (sub == 3) {
                    ordenar_pedido_por_codigo(lista_pedidos);
                    for (int i = 0; i < d; i++)
                        printf("Pedido %d | Cliente: %s | Valor: R$ %.2f | Status: %s\n",
                        lista_pedidos[i].codigo, lista_pedidos[i].c.nome, lista_pedidos[i].valor, lista_pedidos[i].status); } 
                else if (sub == 4) {
                    ordenar_pedido_por_preco(lista_pedidos);
                    for (int i = 0; i < d; i++)
                    printf("Pedido %d | Cliente: %s | Valor: R$ %.2f | Status: %s\n",
                        lista_pedidos[i].codigo, lista_pedidos[i].c.nome, lista_pedidos[i].valor, lista_pedidos[i].status); } 
   
                break;
            }

            case 12: { 
                int cod;
                printf("Digite o codigo do pedido: ");
                scanf("%d", &cod);
                getchar();
                alterar_status_do_pedido(lista_pedidos, cod);
                break;
            }

            case 13:
                printf("\n Voce escolheu Gerar relatorio\n");
                break;
                
                
             
                 
                
                
                
                
            
                
                

            case 0:
                printf("\nSaindo do programa...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (opcao != 0);
    receita_encerrar(); 
    estoque_encerrar();
    free(lista_clientes);
    free(lista_pedidos);

    return 0;
}





   
