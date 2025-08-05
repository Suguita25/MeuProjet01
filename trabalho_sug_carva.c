#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NOME 50

typedef struct Jogador {
    char nome[MAX_NOME];
    int idade;
    struct Jogador *prox;
} Jogador;

typedef struct Competicao {
    int codigo;
    char nome[MAX_NOME];
    char pais_sede[MAX_NOME];
    int num_times;
    struct Clube *clubes;
    struct Competicao *prox;
} Competicao;

typedef struct Clube {
    int codigo;
    char nome[MAX_NOME];
    int ano_fundacao;
    Jogador *jogadores;
    Competicao *competicoes;
    struct Clube *prox;
} Clube;

typedef struct Temporada {
    int ano;
    Competicao *competicoes;
    struct Temporada *prox;
} Temporada;

// Fun��o auxiliar para validar entrada num�rica
int lerNumero(const char *prompt, int min, int max) {
    char buffer[256];
    int numero;
    char *endptr;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Erro ao ler entrada!\n");
            continue;
        }
        buffer[strcspn(buffer, "\n")] = 0; // remove nova linha

        // Verifica se a entrada esta vazia
        if (buffer[0] == '\0') {
            printf("Entrada invalida! Digite um numero.\n");
            continue;
        }

        // Verifica se todos os caracteres s�o d�gitos
        int valid = 1;
        for (int i = 0; buffer[i]; i++) {
            if (!isdigit(buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("Entrada invalida! Digite apenas numeros.\n");
            continue;
        }

        // Converte para numero
        numero = strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Entrada invalida! Digite um numero valido.\n");
            continue;
        }

        // Verifica o intervalo
        if (numero < min || numero > max) {
            printf("Numero fora do intervalo [%d, %d]!\n", min, max);
            continue;
        }

        return numero;
    }
}

// Fun��o auxiliar para ler string n�o vazia
void lerString(const char *prompt, char *dest, int max_len) {
    while (1) {
        printf("%s", prompt);
        if (fgets(dest, max_len, stdin)) {
            dest[strcspn(dest, "\n")] = 0; // Remove a nova linha
            if (strlen(dest) > 0) {
                return;
            }
            printf("Entrada invalida! A string n�o pode ser vazia.\n");
        } else {
            printf("Erro ao ler entrada!\n");
        }
    }
}

// Funcoes de criacao
Clube* criarClube(int codigo, char nome[], int ano) {
    Clube *novo = (Clube*)malloc(sizeof(Clube));
    novo->codigo = codigo;
    strcpy(novo->nome, nome);
    novo->ano_fundacao = ano;
    novo->jogadores = NULL;
    novo->competicoes = NULL;
    novo->prox = NULL;
    return novo;
}

Jogador* criarJogador(char nome[], int idade) {
    Jogador *novo = (Jogador*)malloc(sizeof(Jogador));
    strcpy(novo->nome, nome);
    novo->idade = idade;
    novo->prox = NULL;
    return novo;
}

Competicao* criarCompeticao(int codigo, char nome[], char pais[], int num_times) {
    Competicao *nova = (Competicao*)malloc(sizeof(Competicao));
    nova->codigo = codigo;
    strcpy(nova->nome, nome);
    strcpy(nova->pais_sede, pais);
    nova->num_times = num_times;
    nova->clubes = NULL;
    nova->prox = NULL;
    return nova;
}

Temporada* criarTemporada(int ano) {
    Temporada *novo = (Temporada*)malloc(sizeof(Temporada));
    novo->ano = ano;
    novo->competicoes = NULL;
    novo->prox = NULL;
    return novo;
}

// Funcoes de adicao
void adicionarClube(Clube **lista, int codigo, char nome[], int ano) {
    Clube *atual = *lista;
    while (atual) {
        if (atual->codigo == codigo) {
            printf("Erro: Codigo %05d ja existe.\n", codigo);
            return;
        }
        atual = atual->prox;
    }
    Clube *novo = criarClube(codigo, nome, ano);
    novo->prox = *lista;
    *lista = novo;
}

void adicionarJogador(Clube *clube, char nome[], int idade) {
    if (!clube) return;
    Jogador *novo = criarJogador(nome, idade);
    novo->prox = clube->jogadores;
    clube->jogadores = novo;
}

void adicionarCompeticao(Competicao **lista, int codigo, char nome[], char pais[], int num_times) {
    Competicao *atual = *lista;
    while (atual) {
        if (atual->codigo == codigo) {
            printf("Erro: Codigo %04d ja existe.\n", codigo);
            return;
        }
        atual = atual->prox;
    }
    Competicao *nova = criarCompeticao(codigo, nome, pais, num_times);
    nova->prox = *lista;
    *lista = nova;
}

void adicionarTemporada(Temporada **lista, int ano) {
    Temporada *atual = *lista;
    while (atual) {
        if (atual->ano == ano) {
            printf("Erro: Temporada %d ja existe.\n", ano);
            return;
        }
        atual = atual->prox;
    }
    Temporada *nova = criarTemporada(ano);
    nova->prox = *lista;
    *lista = nova;
}

void adicionarCompeticao_Clube(Clube *clube, int codigo, char nome[], char pais[], int num_times) {
    if (!clube) return;
    Competicao *nova = criarCompeticao(codigo, nome, pais, num_times);
    nova->prox = clube->competicoes;
    clube->competicoes = nova;
}

void adicionarClube_Competicao(Competicao *competicao, Clube *clube) {
    if (!competicao || !clube) return;
    Clube *novo = criarClube(clube->codigo, clube->nome, clube->ano_fundacao);
    novo->prox = competicao->clubes;
    competicao->clubes = novo;
    adicionarCompeticao_Clube(clube, competicao->codigo, competicao->nome, competicao->pais_sede, competicao->num_times);
}

void adicionarCompeticao_Temporada(Temporada *temporada, int codigo, char nome[], char pais[], int num_times) {
    if (!temporada) return;
    Competicao *novo = criarCompeticao(codigo, nome, pais, num_times);
    novo->prox = temporada->competicoes;
    temporada->competicoes = novo;
}

// Funcoes de busca
Clube* buscaClube(Clube *lista, int codigo) {
    Clube *atual = lista;
    while (atual && atual->codigo != codigo) {
        atual = atual->prox;
    }
    return atual;
}

Competicao* buscaCompeticao(Competicao *lista, int codigo) {
    Competicao *atual = lista;
    while (atual && atual->codigo != codigo) {
        atual = atual->prox;
    }
    return atual;
}

Temporada* buscaTemporada(Temporada *lista, int ano) {
    Temporada *atual = lista;
    while (atual && atual->ano != ano) {
        atual = atual->prox;
    }
    return atual;
}

// Funcoes de listagem
void listarJogadores(Clube *clube) {
    if (!clube || !clube->jogadores) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }
    printf("Jogadores do clube %s:\n", clube->nome);
    Jogador *atual = clube->jogadores;
    while (atual) {
        printf("  - %s (Idade: %d)\n", atual->nome, atual->idade);
        atual = atual->prox;
    }
}

void listarClubes(Clube *lista) {
    if (!lista) {
        printf("Nenhum clube cadastrado.\n");
        return;
    }
    printf("\n=== Lista de Clubes ===\n");
    while (lista) {
        printf("Codigo: %05d | Nome: %s | Fundacao: %d\n", lista->codigo, lista->nome, lista->ano_fundacao);
        listarJogadores(lista);
        printf("\n");
        lista = lista->prox;
    }
}

void listarCompeticoes(Competicao *lista) {
    if (!lista) {
        printf("Nenhuma competicao cadastrada.\n");
        return;
    }
    printf("\n=== Lista de Competicoes ===\n");
    while (lista) {
        printf("Codigo: %04d | Nome: %s | Pais: %s | Times: %d\n", lista->codigo, lista->nome, lista->pais_sede, lista->num_times);
        if (lista->clubes) {
            printf("Clubes inscritos:\n");
            Clube *clube = lista->clubes;
            while (clube) {
                printf("  - %s (Codigo: %05d)\n", clube->nome, clube->codigo);
                clube = clube->prox;
            }
        } else {
            printf("  Nenhum clube inscrito.\n");
        }
        printf("\n");
        lista = lista->prox;
    }
}

void listarTemporadas(Temporada *lista) {
    if (!lista) {
        printf("Nenhuma temporada cadastrada.\n");
        return;
    }
    printf("\n=== Lista de Temporadas ===\n");
    while (lista) {
        printf("Temporada: %d\n", lista->ano);
        if (lista->competicoes) {
            printf("Competicoes:\n");
            Competicao *comp = lista->competicoes;
            while (comp) {
                printf("  - %s (Codigo: %04d)\n", comp->nome, comp->codigo);
                comp = comp->prox;
            }
        } else {
            printf("  Nenhuma competicao cadastrada.\n");
        }
        printf("\n");
        lista = lista->prox;
    }
}

void buscarClubeEListarCompeticoes(Clube *clubes, int codigo) {
    Clube *clube = buscaClube(clubes, codigo);
    if (!clube) {
        printf("Clube com codigo %05d nao encontrado.\n", codigo);
        return;
    }
    printf("\n=== Detalhes do Clube ===\n");
    printf("Codigo: %05d | Nome: %s | Fundacao: %d\n", clube->codigo, clube->nome, clube->ano_fundacao);
    if (!clube->competicoes) {
        printf("Nenhuma competicao inscrita.\n");
    } else {
        printf("Competicoes inscritas:\n");
        Competicao *competicao = clube->competicoes;
        while (competicao) {
            printf("  - %s (Codigo: %04d)\n", competicao->nome, competicao->codigo);
            competicao = competicao->prox;
        }
    }
}

void buscarCompeticaoEListarClubes(Competicao *competicoes, int codigo) {
    Competicao *competicao = buscaCompeticao(competicoes, codigo);
    if (!competicao) {
        printf("Competicao com codigo %04d nao encontrada.\n", codigo);
        return;
    }
    printf("\n=== Detalhes da Competicao ===\n");
    printf("Codigo: %04d | Nome: %s | Pais: %s | Times: %d\n", competicao->codigo, competicao->nome, competicao->pais_sede, competicao->num_times);
    if (!competicao->clubes) {
        printf("Nenhum clube inscrito.\n");
    } else {
        printf("Clubes inscritos:\n");
        Clube *clube = competicao->clubes;
        while (clube) {
            printf("  - %s (Codigo: %05d)\n", clube->nome, clube->codigo);
            clube = clube->prox;
        }
    }
}

void buscarTemporadaEListarCompeticoes(Temporada *temporadas, int ano, Competicao *competicoes) {
    Temporada *temporada = buscaTemporada(temporadas, ano);
    if (!temporada) {
        printf("Temporada %d nao encontrada.\n", ano);
        return;
    }
    printf("\n=== Detalhes da Temporada %d ===\n", ano);
    if (!temporada->competicoes) {
        printf("Nenhuma competicao cadastrada.\n");
        return;
    }
    Competicao *comp = temporada->competicoes;
    while (comp) {
        printf("Competicao: %s (Codigo: %04d)\n", comp->nome, comp->codigo);
        buscarCompeticaoEListarClubes(competicoes, comp->codigo);
        printf("\n");
        comp = comp->prox;
    }
}

// Funcoes de remocao
void removerJogador(Clube *clube, char nome[]) {
    if (!clube || !clube->jogadores) {
        printf("Clube ou lista de jogadores vazia.\n");
        return;
    }
    Jogador *atual = clube->jogadores, *anterior = NULL;
    while (atual && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Jogador '%s' nao encontrado.\n", nome);
        return;
    }
    if (!anterior) clube->jogadores = atual->prox;
    else anterior->prox = atual->prox;
    free(atual);
    printf("Jogador '%s' removido com sucesso!\n", nome);
}

void removerClube(Clube **lista, int codigo, Competicao *competicoes) {
    Clube *atual = *lista, *anterior = NULL;
    while (atual && atual->codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Clube com codigo %05d nao encontrado.\n", codigo);
        return;
    }
    // Remove from competitions
    Competicao *comp = competicoes;
    while (comp) {
        Clube *clube_comp = comp->clubes, *ant_comp = NULL;
        while (clube_comp && clube_comp->codigo != codigo) {
            ant_comp = clube_comp;
            clube_comp = clube_comp->prox;
        }
        if (clube_comp) {
            if (!ant_comp) comp->clubes = clube_comp->prox;
            else ant_comp->prox = clube_comp->prox;
            free(clube_comp);
        }
        comp = comp->prox;
    }
    // Free players and competitions
    Jogador *jog = atual->jogadores;
    while (jog) {
        Jogador *temp = jog;
        jog = jog->prox;
        free(temp);
    }
    Competicao *comp_clube = atual->competicoes;
    while (comp_clube) {
        Competicao *temp = comp_clube;
        comp_clube = comp_clube->prox;
        free(temp);
    }
    if (!anterior) *lista = atual->prox;
    else anterior->prox = atual->prox;
    free(atual);
    printf("Clube removido com sucesso!\n");
}

void removerCompeticao(Competicao **lista, int codigo) {
    Competicao *atual = *lista, *anterior = NULL;
    while (atual && atual->codigo != codigo) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Competicao com codigo %04d nao encontrada.\n", codigo);
        return;
    }
    if (!anterior) *lista = atual->prox;
    else anterior->prox = atual->prox;
    Clube *clube = atual->clubes;
    while (clube) {
        Clube *temp = clube;
        clube = clube->prox;
        free(temp);
    }
    free(atual);
    printf("Competicao removida com sucesso!\n");
}

void removerTemporada(Temporada **lista, int ano) {
    Temporada *atual = *lista, *anterior = NULL;
    while (atual && atual->ano != ano) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Temporada %d nao encontrada.\n", ano);
        return;
    }
    if (!anterior) *lista = atual->prox;
    else anterior->prox = atual->prox;
    Competicao *comp = atual->competicoes;
    while (comp) {
        Competicao *temp = comp;
        comp = comp->prox;
        free(temp);
    }
    free(atual);
    printf("Temporada removida com sucesso!\n");
}

void removerClubeDeCompeticao(Competicao *competicao, int codigoClube) {
    if (!competicao || !competicao->clubes) {
        printf("Competicao ou lista de clubes vazia.\n");
        return;
    }
    Clube *atual = competicao->clubes, *anterior = NULL;
    while (atual && atual->codigo != codigoClube) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Clube com codigo %05d nao encontrado na competicao.\n", codigoClube);
        return;
    }
    if (!anterior) competicao->clubes = atual->prox;
    else anterior->prox = atual->prox;
    free(atual);
    printf("Clube removido da competicao com sucesso!\n");
}

void removerCompeticaoDeTemporada(Temporada *temporada, int codigoCompeticao) {
    if (!temporada || !temporada->competicoes) {
        printf("Temporada ou lista de competicoes vazia.\n");
        return;
    }
    Competicao *atual = temporada->competicoes, *anterior = NULL;
    while (atual && atual->codigo != codigoCompeticao) {
        anterior = atual;
        atual = atual->prox;
    }
    if (!atual) {
        printf("Competicao com codigo %04d nao encontrada na temporada.\n", codigoCompeticao);
        return;
    }
    if (!anterior) temporada->competicoes = atual->prox;
    else anterior->prox = atual->prox;
    free(atual);
    printf("Competicao removida da temporada com sucesso!\n");
}

// Funcoes de salvamento e carregamento
typedef struct { int codigo; char nome[MAX_NOME]; int ano_fundacao; } ClubeArquivo;
typedef struct { int codigo; char nome[MAX_NOME]; char pais_sede[MAX_NOME]; int num_times; } CompeticaoArquivo;
typedef struct { int ano; } TemporadaArquivo;
typedef struct { char nome[MAX_NOME]; int idade; int codigo_clube; } JogadorArquivo;
typedef struct { int codigo_competicao; int codigo_clube; } ClubeCompeticaoArquivo;
typedef struct { int codigo_competicao; int ano_temporada; } CompeticaoTemporadaArquivo;

void salvarClubes(Clube *lista) {
    FILE *arquivo = fopen("clubes.dat", "wb");
    while (lista) {
        ClubeArquivo c = {lista->codigo, "", lista->ano_fundacao};
        strcpy(c.nome, lista->nome);
        fwrite(&c, sizeof(ClubeArquivo), 1, arquivo);
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarClubes(Clube **lista) {
    FILE *arquivo = fopen("clubes.dat", "rb");
    if (!arquivo) return;
    ClubeArquivo c;
    while (fread(&c, sizeof(ClubeArquivo), 1, arquivo)) {
        // Valida c�digo de 5 d�gitos ao carregar
        if (c.codigo >= 10000 && c.codigo <= 99999) {
            adicionarClube(lista, c.codigo, c.nome, c.ano_fundacao);
        }
    }
    fclose(arquivo);
}

void salvarCompeticao(Competicao *lista) {
    FILE *arquivo = fopen("competicoes.dat", "wb");
    while (lista) {
        CompeticaoArquivo c = {lista->codigo, "", "", lista->num_times};
        strcpy(c.nome, lista->nome);
        strcpy(c.pais_sede, lista->pais_sede);
        fwrite(&c, sizeof(CompeticaoArquivo), 1, arquivo);
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarCompeticoes(Competicao **lista) {
    FILE *arquivo = fopen("competicoes.dat", "rb");
    if (!arquivo) return;
    CompeticaoArquivo c;
    while (fread(&c, sizeof(CompeticaoArquivo), 1, arquivo)) {
        // Valida c�digo de 4 d�gitos ao carregar
        if (c.codigo >= 1000 && c.codigo <= 9999) {
            adicionarCompeticao(lista, c.codigo, c.nome, c.pais_sede, c.num_times);
        }
    }
    fclose(arquivo);
}

void salvarTemporada(Temporada *lista) {
    FILE *arquivo = fopen("temporadas.dat", "wb");
    while (lista) {
        TemporadaArquivo c = {lista->ano};
        fwrite(&c, sizeof(TemporadaArquivo), 1, arquivo);
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarTemporada(Temporada **lista) {
    FILE *arquivo = fopen("temporadas.dat", "rb");
    if (!arquivo) return;
    TemporadaArquivo c;
    while (fread(&c, sizeof(TemporadaArquivo), 1, arquivo)) {
        adicionarTemporada(lista, c.ano);
    }
    fclose(arquivo);
}

void salvarJogadores(Clube *lista) {
    FILE *arquivo = fopen("jogadores.dat", "wb");
    while (lista) {
        Jogador *jogador = lista->jogadores;
        while (jogador) {
            JogadorArquivo j = {"", jogador->idade, lista->codigo};
            strcpy(j.nome, jogador->nome);
            fwrite(&j, sizeof(JogadorArquivo), 1, arquivo);
            jogador = jogador->prox;
        }
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarJogadores(Clube *lista) {
    FILE *arquivo = fopen("jogadores.dat", "rb");
    if (!arquivo) return;
    JogadorArquivo j;
    while (fread(&j, sizeof(JogadorArquivo), 1, arquivo)) {
        Clube *clube = buscaClube(lista, j.codigo_clube);
        if (clube) adicionarJogador(clube, j.nome, j.idade);
    }
    fclose(arquivo);
}

void salvarClubesPorCompeticao(Competicao *lista) {
    FILE *arquivo = fopen("clubes_competicao.dat", "wb");
    while (lista) {
        Clube *clube = lista->clubes;
        while (clube) {
            ClubeCompeticaoArquivo cc = {lista->codigo, clube->codigo};
            fwrite(&cc, sizeof(ClubeCompeticaoArquivo), 1, arquivo);
            clube = clube->prox;
        }
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarClubesPorCompeticao(Competicao *lista, Clube *clubes) {
    FILE *arquivo = fopen("clubes_competicao.dat", "rb");
    if (!arquivo) return;
    ClubeCompeticaoArquivo cc;
    while (fread(&cc, sizeof(ClubeCompeticaoArquivo), 1, arquivo)) {
        Competicao *competicao = buscaCompeticao(lista, cc.codigo_competicao);
        Clube *clube = buscaClube(clubes, cc.codigo_clube);
        if (!competicao || !clube) {
            printf("Erro: Clube ou competi��o n�o encontrado no arquivo.\n");
            continue;
        }
        adicionarClube_Competicao(competicao, clube);
    }
    fclose(arquivo);
}

void salvarCompeticaoPorTemporada(Temporada *lista) {
    FILE *arquivo = fopen("competicao_temporada.dat", "wb");
    while (lista) {
        Competicao *competicao = lista->competicoes;
        while (competicao) {
            CompeticaoTemporadaArquivo ct = {competicao->codigo, lista->ano};
            fwrite(&ct, sizeof(CompeticaoTemporadaArquivo), 1, arquivo);
            competicao = competicao->prox;
        }
        lista = lista->prox;
    }
    fclose(arquivo);
}

void carregarCompeticoesPorTemporada(Temporada *lista, Competicao *competicoes) {
    FILE *arquivo = fopen("competicao_temporada.dat", "rb");
    if (!arquivo) return;
    CompeticaoTemporadaArquivo ct;
    while (fread(&ct, sizeof(CompeticaoTemporadaArquivo), 1, arquivo)) {
        Temporada *temporada = buscaTemporada(lista, ct.ano_temporada);
        Competicao *competicao = buscaCompeticao(competicoes, ct.codigo_competicao);
        if (temporada && competicao) {
            adicionarCompeticao_Temporada(temporada, competicao->codigo, competicao->nome, competicao->pais_sede, competicao->num_times);
        }
    }
    fclose(arquivo);
}

// Funcao para liberar memoria
void liberarClubes(Clube **lista) {
    Clube *atual = *lista;
    while (atual) {
        Clube *prox = atual->prox;
        Jogador *jogador = atual->jogadores;
        while (jogador) {
            Jogador *proxJ = jogador->prox;
            free(jogador);
            jogador = proxJ;
        }
        Competicao *comp = atual->competicoes;
        while (comp) {
            Competicao *proxC = comp->prox;
            free(comp);
            comp = proxC;
        }
        free(atual);
        atual = prox;
    }
    *lista = NULL;
}

void liberarCompeticoes(Competicao **lista) {
    Competicao *atual = *lista;
    while (atual) {
        Competicao *prox = atual->prox;
        Clube *clube = atual->clubes;
        while (clube) {
            Clube *proxC = clube->prox;
            free(clube);
            clube = proxC;
        }
        free(atual);
        atual = prox;
    }
    *lista = NULL;
}

void liberarTemporadas(Temporada **lista) {
    Temporada *atual = *lista;
    while (atual) {
        Temporada *prox = atual->prox;
        Competicao *comp = atual->competicoes;
        while (comp) {
            Competicao *proxC = comp->prox;
            free(comp);
            comp = proxC;
        }
        free(atual);
        atual = prox;
    }
    *lista = NULL;
}

// Funcao principal
int main() {
    Clube *clubes = NULL;
    Competicao *competicoes = NULL;
    Temporada *temporadas = NULL;

    carregarClubes(&clubes);
    carregarCompeticoes(&competicoes);
    carregarTemporada(&temporadas);
    carregarJogadores(clubes);
    carregarClubesPorCompeticao(competicoes, clubes);
    carregarCompeticoesPorTemporada(temporadas, competicoes);

    int opcao;
    do {
        printf("\n========================================\n");
        printf("   JOGO DREAM SOCCER   \n");
        printf("========================================\n");
        printf("1. Gerenciar Clubes\n");
        printf("2. Gerenciar Competicoes\n");
        printf("3. Gerenciar Temporadas\n");
        printf("0. Salvar e Sair\n");
        opcao = lerNumero("Escolha uma opcao: ", 0, 3);

        if (opcao == 1) {
            printf("\n--- Gerenciar Clubes ---\n");
            printf("1. Adicionar novo clube\n");
            printf("2. Listar todos os clubes e jogadores\n");
            printf("3. Remover clube\n");
            printf("4. Adicionar jogador\n");
            printf("5. Remover jogador\n");
            printf("6. Buscar clube e listar competicoes\n");
            opcao = lerNumero("Escolha uma opcao: ", 1, 6);

            if (opcao == 1) {
                int cod, ano;
                char nome[MAX_NOME];
                cod = lerNumero("Codigo (5 digitos): ", 10000, 99999);
                lerString("Nome: ", nome, MAX_NOME);
                ano = lerNumero("Ano de fundacao (ex: 1900-2025): ", 1800, 2025);
                adicionarClube(&clubes, cod, nome, ano);
                printf("Clube '%s' adicionado com sucesso!\n", nome);
            } else if (opcao == 2) {
                listarClubes(clubes);
            } else if (opcao == 3) {
                int cod = lerNumero("Codigo do clube a remover (5 digitos): ", 10000, 99999);
                removerClube(&clubes, cod, competicoes);
            } else if (opcao == 4) {
                int cod, idade;
                char nome[MAX_NOME];
                cod = lerNumero("Codigo do clube (5 digitos): ", 10000, 99999);
                Clube *clube = buscaClube(clubes, cod);
                if (!clube) {
                    printf("Clube nao encontrado!\n");
                    continue;
                }
                lerString("Nome do jogador: ", nome, MAX_NOME);
                idade = lerNumero("Idade (ex: 16-50): ", 16, 50);
                adicionarJogador(clube, nome, idade);
                printf("Jogador '%s' adicionado ao clube '%s'!\n", nome, clube->nome);
            } else if (opcao == 5) {
                int cod;
                char nome[MAX_NOME];
                cod = lerNumero("Codigo do clube (5 digitos): ", 10000, 99999);
                Clube *clube = buscaClube(clubes, cod);
                if (!clube) {
                    printf("Clube nao encontrado!\n");
                    continue;
                }
                lerString("Nome do jogador a remover: ", nome, MAX_NOME);
                removerJogador(clube, nome);
            } else if (opcao == 6) {
                int cod = lerNumero("Codigo do clube (5 digitos): ", 10000, 99999);
                buscarClubeEListarCompeticoes(clubes, cod);
            }
        } else if (opcao == 2) {
            printf("\n--- Gerenciar Competicoes ---\n");
            printf("1. Adicionar nova competicao\n");
            printf("2. Listar todas as competicoes e clubes\n");
            printf("3. Remover competicao\n");
            printf("4. Adicionar clube a uma competicao\n");
            printf("5. Remover clube de uma competicao\n");
            printf("6. Buscar competicao e listar clubes\n");
            opcao = lerNumero("Escolha uma opcao: ", 1, 6);

            if (opcao == 1) {
                int cod, times;
                char nome[MAX_NOME], pais[MAX_NOME];
                cod = lerNumero("Codigo (4 digitos): ", 1000, 9999);
                lerString("Nome: ", nome, MAX_NOME);
                lerString("Pais sede: ", pais, MAX_NOME);
                times = lerNumero("Numero de times (ex: 2-100): ", 2, 100);
                adicionarCompeticao(&competicoes, cod, nome, pais, times);
                printf("Competicao '%s' adicionada com sucesso!\n", nome);
            } else if (opcao == 2) {
                listarCompeticoes(competicoes);
            } else if (opcao == 3) {
                int cod = lerNumero("Codigo da competicao a remover (4 digitos): ", 1000, 9999);
                removerCompeticao(&competicoes, cod);
            } else if (opcao == 4) {
                int codComp, codClube;
                codComp = lerNumero("Codigo da competicao (4 digitos): ", 1000, 9999);
                Competicao *comp = buscaCompeticao(competicoes, codComp);
                if (!comp) {
                    printf("Competicao nao encontrada!\n");
                    continue;
                }
                codClube = lerNumero("Codigo do clube (5 digitos): ", 10000, 99999);
                Clube *clube = buscaClube(clubes, codClube);
                if (!clube) {
                    printf("Clube nao encontrado!\n");
                    continue;
                }
                adicionarClube_Competicao(comp, clube);
                printf("Clube '%s' adicionado a competicao '%s'!\n", clube->nome, comp->nome);
            } else if (opcao == 5) {
                int codComp, codClube;
                codComp = lerNumero("Codigo da competicao (4 digitos): ", 1000, 9999);
                Competicao *comp = buscaCompeticao(competicoes, codComp);
                if (!comp) {
                    printf("Competicao nao encontrada!\n");
                    continue;
                }
                codClube = lerNumero("Codigo do clube (5 digitos): ", 10000, 99999);
                removerClubeDeCompeticao(comp, codClube);
            } else if (opcao == 6) {
                int cod = lerNumero("Codigo da competicao (4 digitos): ", 1000, 9999);
                buscarCompeticaoEListarClubes(competicoes, cod);
            }
        } else if (opcao == 3) {
            printf("\n--- Gerenciar Temporadas ---\n");
            printf("1. Adicionar nova temporada\n");
            printf("2. Listar todas as temporadas\n");
            printf("3. Remover temporada\n");
            printf("4. Adicionar competicao a uma temporada\n");
            printf("5. Remover competicao de uma temporada\n");
            printf("6. Buscar temporada e listar competicoes\n");
            opcao = lerNumero("Escolha uma opcao: ", 1, 6);

            if (opcao == 1) {
                int ano = lerNumero("Ano da temporada (ex: 1900-2025): ", 1900, 2025);
                adicionarTemporada(&temporadas, ano);
                printf("Temporada %d adicionada com sucesso!\n", ano);
            } else if (opcao == 2) {
                listarTemporadas(temporadas);
            } else if (opcao == 3) {
                int ano = lerNumero("Ano da temporada a remover (ex: 1900-2025): ", 1900, 2025);
                removerTemporada(&temporadas, ano);
            } else if (opcao == 4) {
                int ano, codComp;
                ano = lerNumero("Ano da temporada (ex: 1900-2025): ", 1900, 2025);
                Temporada *temp = buscaTemporada(temporadas, ano);
                if (!temp) {
                    printf("Temporada nao encontrada!\n");
                    continue;
                }
                codComp = lerNumero("Codigo da competicao (4 digitos): ", 1000, 9999);
                Competicao *comp = buscaCompeticao(competicoes, codComp);
                if (!comp) {
                    printf("Competicao nao encontrada!\n");
                    continue;
                }
                adicionarCompeticao_Temporada(temp, comp->codigo, comp->nome, comp->pais_sede, comp->num_times);
                printf("Competicao '%s' adicionada a temporada %d!\n", comp->nome, ano);
            } else if (opcao == 5) {
                int ano, codComp;
                ano = lerNumero("Ano da temporada (ex: 1900-2025): ", 1900, 2025);
                Temporada *temp = buscaTemporada(temporadas, ano);
                if (!temp) {
                    printf("Temporada nao encontrada!\n");
                    continue;
                }
                codComp = lerNumero("Codigo da competicao (4 digitos): ", 1000, 9999);
                removerCompeticaoDeTemporada(temp, codComp);
            } else if (opcao == 6) {
                int ano = lerNumero("Ano da temporada (ex: 1900-2025): ", 1900, 2025);
                buscarTemporadaEListarCompeticoes(temporadas, ano, competicoes);
            }
        }
    } while (opcao != 0);

    salvarClubes(clubes);
    salvarCompeticao(competicoes);
    salvarTemporada(temporadas);
    salvarJogadores(clubes);
    salvarClubesPorCompeticao(competicoes);
    salvarCompeticaoPorTemporada(temporadas);
    printf("Dados salvos com sucesso! Encerrando...\n");

    liberarClubes(&clubes);
    liberarCompeticoes(&competicoes);
    liberarTemporadas(&temporadas);

    return 0;
}
