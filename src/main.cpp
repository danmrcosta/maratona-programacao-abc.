#include <stdio.h>
#include <string.h>
#include <ctype.h>

// esse arquivo usa & (referencia), entao tem que compilar como C++ (g++), nao como C
// se compilar com gcc ele nem passa da compilacao

#define MAX_EQUIPES 5000        // limite de equipes que o programa aceita
#define QNT_PROBLEMAS 14        // A ate N
#define QNT_INTEGRANTES 3       // cada equipe tem 3 integrantes
#define EQUIPE_INSTITUICAO 50   // tamanho maximo do nome da equipe e da instituicao
#define NOME_INTEGRANTE 100     // tamanho maximo do nome de um integrante

// Guarda o desempenho de uma equipe em UM problema.
// Como sao 14 problemas, cada equipe tem um vetor com 14 desses.
typedef struct {
  int resolvido;       // 1 = resolveu o problema, 0 = ainda nao
  int minutos;         // minuto da submissao que resolveu (0 se nao resolveu)
  int qnt_submissoes;  // quantas submissoes a equipe fez nesse problema (conta os erros tambem, pra penalidade)
} DESEMPENHO;

// Guarda todos os dados de uma equipe.
// O "+1" nos tamanhos e por causa do '\0' no final da string.
typedef struct {
  char nome_equipe[EQUIPE_INSTITUICAO + 1];
  char instituicao_origem[EQUIPE_INSTITUICAO + 1];
  char nome_integrantes[QNT_INTEGRANTES][NOME_INTEGRANTE + 1];  // matriz: 3 linhas (integrantes), 100 colunas
  DESEMPENHO problemas[QNT_PROBLEMAS];                          // um registro de desempenho pra cada problema
} EQUIPES;

// Prototipos: avisam o compilador que essas funcoes existem e qual e a assinatura delas.
// Sem isso a gente nao conseguiria chamar uma funcao antes de escrever o corpo dela.

void limpar_nova_linha(char s[]); // troca o '\n' que o fgets guarda por '\0'
void limpar_buffer();             // descarta o que sobrou no buffer depois de um scanf

int nome_pessoa_valido(const char nome[]);              // valida nome de integrante
int nome_equipe_instituicao_valido(const char nome[]);  // valida nome de equipe ou instituicao

void dados_equipe(EQUIPES &equipe);                                                    // le os dados de uma equipe
void cadastro_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade);                 // cadastra ou atualiza uma equipe
int buscar_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade, const char nome[]);  // devolve o indice da equipe ou -1

int veredito_valido(const char veredito[]);
void registrar_submissao(EQUIPES &equipe, char problema, int tempo, const char veredito[]);
void realizar_submissao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

void buscar_por_instituicao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

void menu(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade);

int tempo_total(EQUIPES &equipe);      // tempo total com penalidade
int conta_resolvidos(EQUIPES &equipe); // quantos problemas a equipe resolveu

void impressao_gabarito(EQUIPES &equipe); // imprime A / X / - de cada problema

void organizacao_decrescente(EQUIPES (&equipe)[MAX_EQUIPES], int quantidade); // ordena pro placar

void imprimir_placar(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

// Remove o '\n' que o fgets guarda no final da string.
// O fgets le a linha inteira, entao o Enter vai junto e isso quebra as comparacoes com strcmp.
void limpar_nova_linha(char s[]){
  for(int k = 0; s[k] != '\0'; k++){          // percorre ate o fim da string
    if(s[k] == '\n'){ s[k] = '\0'; break; }   // achou o Enter: troca por fim de string e para
  }
}

// Limpa o que ficou no buffer de entrada depois de um scanf.
// O scanf("%d") le o numero mas deixa o Enter no buffer, e isso atrapalha o proximo fgets.
// Nao da pra usar fflush(stdin) porque o comportamento dele e indefinido.
void limpar_buffer(){
  int lixo;
  while ((lixo = getchar()) != '\n' && lixo != EOF);   // le e joga fora ate o Enter ou ate acabar a entrada
}

// Valida o nome de um integrante.
// Regras: de 5 a 100 caracteres, so letra/espaco/hifen/apostrofo,
// nao pode comecar nem terminar com espaco, e precisa ter nome E sobrenome.
int nome_pessoa_valido(const char nome[]){
  int tamanho = strlen(nome);
  if(tamanho < 5 || tamanho > NOME_INTEGRANTE) return 0;        // fora do limite de tamanho
  if(nome[0] == ' ' || nome[tamanho - 1] == ' ') return 0;      // comeca ou termina com espaco

  int tem_espaco = 0;         // vira 1 quando acha o primeiro espaco
  int tem_letra_antes = 0;    // tem letra antes do espaco (o nome)
  int tem_letra_depois = 0;   // tem letra depois do espaco (o sobrenome)

  for(int i = 0; i < tamanho; i++){
    char c = nome[i];
    if(!(isalpha(c) || c == ' ' || c == '-' || c == '\'')){
      return 0;                                // apareceu caractere que nao pode
    }
    if(c == ' ') tem_espaco = 1;               // aqui validamos se tem nome e sobrenome
    else if(isalpha(c)){                        
      if(!tem_espaco) tem_letra_antes = 1;     // ainda antes do espaco
      else tem_letra_depois = 1;               // ja passou do espaco
    }
  }

  // so aceita se tem espaco E letra dos dois lados (ou seja, nome e sobrenome)
  return (tem_espaco && tem_letra_antes && tem_letra_depois);
}

// Valida nome de equipe ou de instituicao: so precisa ter de 1 a 50 caracteres.
int nome_equipe_instituicao_valido(const char nome[]){
  int tamanho = strlen(nome);
  return (tamanho >= 1 && tamanho <= EQUIPE_INSTITUICAO);
}

// Le e valida nome da equipe, instituicao e os 3 integrantes.
// Cada leitura fica presa num do-while ate o usuario digitar algo valido.
void dados_equipe(EQUIPES &equipe){

  // 1. Nome da equipe
  do{
    printf("Digite o nome da equipe (max %d caracteres):\n", EQUIPE_INSTITUICAO);
    fgets(equipe.nome_equipe, sizeof(equipe.nome_equipe), stdin);   // sizeof garante que nao estoura o vetor
    limpar_nova_linha(equipe.nome_equipe);
    if(!nome_equipe_instituicao_valido(equipe.nome_equipe))     // chamamos a validacao do nome
      printf("Nome da equipe deve ter 1 a %d caracteres!\n", EQUIPE_INSTITUICAO);
  } while(!nome_equipe_instituicao_valido(equipe.nome_equipe));     // roda o loop ate dar certo

  // 2. Instituicao de origem
  do{
    printf("Digite a instituicao de origem (max %d caracteres):\n", EQUIPE_INSTITUICAO);
    fgets(equipe.instituicao_origem, sizeof(equipe.instituicao_origem), stdin);
    limpar_nova_linha(equipe.instituicao_origem);
    if(!nome_equipe_instituicao_valido(equipe.instituicao_origem))      // chamamos a validacao do nome
      printf("Instituicao deve ter 1 a %d caracteres!\n", EQUIPE_INSTITUICAO);
  } while(!nome_equipe_instituicao_valido(equipe.instituicao_origem));      // roda o loop ate dar certo

  // 3. Os 3 integrantes (o for muda a linha da matriz que esta sendo lida)
  for(int i = 0; i < QNT_INTEGRANTES; i++){
    do{
      printf("Digite o nome do %d integrante:\n", i + 1);
      fgets(equipe.nome_integrantes[i], sizeof(equipe.nome_integrantes[i]), stdin);
      limpar_nova_linha(equipe.nome_integrantes[i]);

      if(!nome_pessoa_valido(equipe.nome_integrantes[i]))
        printf("Nome invalido! Use somente letras, espaco, hifen e apostrofo, 5 a %d caracteres, com nome e sobrenome.\n", NOME_INTEGRANTE);

    } while(!nome_pessoa_valido(equipe.nome_integrantes[i]));
  }
}

// Cadastra uma equipe nova ou, se o nome ja existir, pergunta se o usuario quer atualizar os dados.
void cadastro_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade){

    EQUIPES nova_equipe = {0};  // zera a struct inteira
    dados_equipe(nova_equipe);

    int indice = buscar_equipe(equipes, quantidade, nova_equipe.nome_equipe);

    if (indice != -1) {         // achou: a equipe ja esta cadastrada
        char resposta[10];

        printf("Essa equipe ja existe.\n");
        printf("Deseja atualizar seus dados? (S/N): ");     // damos a opcao de atualizar ou nao
        fgets(resposta, sizeof(resposta), stdin);
        limpar_nova_linha(resposta);        // chamamos essa funcao depois de cada fgets

        // aceita 's' ou 'S', mas so se for 1 letra (o resposta[1] == '\0' garante isso)
        if (toupper(resposta[0]) == 'S' && resposta[1] == '\0') {
            strcpy(equipes[indice].instituicao_origem, nova_equipe.instituicao_origem);     // usamos strcpy para atribuir a string ja que nao da sem ele

            for (int i = 0; i < QNT_INTEGRANTES; i++) {
                strcpy(equipes[indice].nome_integrantes[i], nova_equipe.nome_integrantes[i]);
            }

            // o desempenho tambem volta a zero, porque a equipe foi recadastrada
            for(int i = 0; i < QNT_PROBLEMAS; i++) {
                equipes[indice].problemas[i] = nova_equipe.problemas[i];    // percorremos cada problema com o loop e recebe 0, ja que a struct nova_equipe foi inicializada com 0 no inicio da funcao
            }

            printf("Equipe atualizada com sucesso!\n");
        } else {
            printf("Atualizacao cancelada.\n");
        }

        return;   // em qualquer um dos casos volta, porque a equipe ja existia
    }

    // nao existia: grava no fim do vetor e incrementa a quantidade
    equipes[quantidade] = nova_equipe;
    quantidade++;
    printf("Equipe cadastrada com sucesso!\n");
}

// Procura a equipe pelo nome e devolve a posicao dela no vetor.
// Retorna -1 se nao achar, que e o valor que o resto do codigo usa como "nao existe".
int buscar_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade, const char nome[]){

  for(int i = 0; i < quantidade; i++){
    if(strcmp(equipes[i].nome_equipe, nome) == 0){
      return i;
    }
  }

  return -1;
}

// Devolve 1 se o veredito e uma das siglas aceitas e 0 se nao for.
int veredito_valido(const char veredito[]){
  return (strcmp(veredito, "AC") == 0 || strcmp(veredito, "PE") == 0 ||
          strcmp(veredito, "MLE") == 0 || strcmp(veredito, "TLE") == 0 ||
          strcmp(veredito, "WA") == 0);
}

// Pede os dados de uma submissao e manda pra registrar_submissao.
// Cada campo tem um while que so sai quando a entrada for valida.
void realizar_submissao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade){

    char nome[EQUIPE_INSTITUICAO + 1], veredito[100], problema;
    int indice, tempo;

    // 1. Nome da equipe. Fica pedindo ate achar uma equipe cadastrada.
    while (1) {
        printf("Digite o nome da equipe:\n");
        fgets(nome, sizeof(nome), stdin);
        limpar_nova_linha(nome);

        indice = buscar_equipe(equipes, quantidade, nome);
        if (indice != -1) break;        // quando acha a equipe, sai do loop
        printf("Equipe nao encontrada! Tente novamente.\n");
    }
    printf("Equipe encontrada!\n");

    // 2. Problema: aceita 'a'..'n' e 'A'..'N', e guarda sempre em maiuscula.
    // O scanf devolve 1 quando conseguiu ler; se devolver 0 e porque o usuario digitou outra coisa.
    while (1) {
        printf("Digite o problema (A ate N):\n");
        int lidos = scanf(" %c", &problema);   // o espaco antes do %c pula espacos e Enter que sobraram
        limpar_buffer();

        problema = toupper(problema);
        if (lidos == 1 && problema >= 'A' && problema <= 'N') break;
        printf("Problema invalido!\n");
    }

    // 3. Tempo: tem que ser numero e nao pode ser negativo.
    while (1) {
        printf("Digite o tempo:\n");
        int lidos = scanf("%d", &tempo);
        limpar_buffer();        // utilizamos a funcao de limpar buffer pois usamos o scanf, que deixa lixo no buffer

        if (lidos == 1 && tempo >= 0) break;        // para o loop se leu um numero e ele nao e negativo
        printf("Tempo invalido!\n");
    }

    // 4. Veredito: le como string, passa tudo pra maiuscula e valida.
    while (1) {
        printf("Digite o veredito (AC, PE, MLE, TLE ou WA):\n");
        fgets(veredito, sizeof(veredito), stdin);
        limpar_nova_linha(veredito);

        for (int i = 0; veredito[i] != '\0'; i++) {
            veredito[i] = toupper(veredito[i]);     // passa tudo pra maiuscula, assim o usuario pode digitar "ac" ou "Ac" que vai ser aceito
        }

        if (veredito_valido(veredito)) break;       // chama a funcao de validacao do veredito, se for valido sai do loop
        printf("Veredito invalido!\n");
    }

    registrar_submissao(equipes[indice], problema, tempo, veredito);
}

// Registra a submissao no desempenho da equipe.
// Se o problema ja estava resolvido, a submissao e ignorada (nao conta nem pra penalidade).
void registrar_submissao(EQUIPES &equipe, char problema, int tempo, const char veredito[]){

    int posicao = problema - 'A';   // 'A' vira 0, 'B' vira 1, ... 'N' vira 13

    if(equipe.problemas[posicao].resolvido == 1){
        printf("Problema ja resolvido, submissao ignorada.\n");
        return;
    };   // ja resolvido: ignora a submissao

    equipe.problemas[posicao].qnt_submissoes++;   // ainda nao resolveu, entao conta mais uma submissao

    // AC e PE contam como aceitos. Nesse caso guarda o minuto em que resolveu.
    if(strcmp(veredito, "AC") == 0 || strcmp(veredito, "PE") == 0){     // se for um dos vereditos de resposta correta 
      equipe.problemas[posicao].resolvido = 1;
      equipe.problemas[posicao].minutos = tempo;
    }

    printf("Submissao registrada com sucesso!\n");
}

// Busca todas as equipes de uma instituicao e mostra em ordem alfabetica de nome de equipe.
void buscar_por_instituicao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade){

    char instituicao[EQUIPE_INSTITUICAO + 1];
    int indices[MAX_EQUIPES];       // guarda so as posicoes das equipes encontradas
    int encontrados = 0;

    // Leitura da instituicao (com validacao, igual ao cadastro)
    do {
        printf("Digite a instituicao (1 a %d caracteres):\n", EQUIPE_INSTITUICAO);

        if(fgets(instituicao, sizeof(instituicao), stdin) == NULL){
            return;                 // fim da entrada, sai da funcao
        }

        limpar_nova_linha(instituicao);

        if(!nome_equipe_instituicao_valido(instituicao)){
            printf("Instituicao invalida: use de 1 a %d caracteres.\n", EQUIPE_INSTITUICAO);
        }

    } while(!nome_equipe_instituicao_valido(instituicao));

    // Varre o vetor todo e guarda as posicoes que batem com a instituicao digitada
    for(int i = 0; i < quantidade; i++){
        if(strcmp(equipes[i].instituicao_origem, instituicao) == 0){
            indices[encontrados] = i;
            encontrados++;
        }
    }

    if(encontrados == 0){
        printf("Nenhuma equipe dessa instituicao.\n");
        return;                     // nao tem nada pra mostrar
    }

    // Ordena so o vetor de indices, comparando os nomes das equipes.
    // Assim o vetor original nao e alterado (o placar continua na ordem que estava).
    for(int i = 0; i < encontrados - 1; i++){
        for(int j = 0; j < encontrados - i - 1; j++){
            if(strcmp(equipes[indices[j]].nome_equipe,
                equipes[indices[j + 1]].nome_equipe) > 0){      // bubble sort, nao fizemos como funcao separada porque e so aqui que usamos
                int aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    // Mostra cada equipe encontrada com os integrantes
    for(int i = 0; i < encontrados; i++){
        int e = indices[i];         // e = posicao real da equipe no vetor principal

        printf("\nEquipe: %s\n", equipes[e].nome_equipe);
        for(int k = 0; k < QNT_INTEGRANTES; k++){
            printf("Integrante %d: %s\n", k + 1, equipes[e].nome_integrantes[k]);
        }
    }
}

// Calcula o tempo total da equipe do jeito que o placar usa:
// soma o minuto de cada problema resolvido + 5 minutos por submissao errada antes do AC.
// O "-1" tira a propria submissao que acertou, que nao vale penalidade.
int tempo_total(EQUIPES &equipe){
    int total = 0;
    for(int i = 0; i < QNT_PROBLEMAS; i++){
        if(equipe.problemas[i].resolvido == 1){
            total += equipe.problemas[i].minutos;
            total += (equipe.problemas[i].qnt_submissoes - 1) * 5;
        }
    }
    return total;
}

// Conta quantos problemas a equipe resolveu. Isso e o criterio principal do placar.
int conta_resolvidos(EQUIPES &equipe){
    int total = 0;
    for(int i = 0; i < QNT_PROBLEMAS; i++) {
        if(equipe.problemas[i].resolvido == 1) {
            total++;
        }
    }
    return total;
}

// Imprime a situacao de cada problema, na ordem A..N:
// "A" = acertou, "X" = tentou e nao acertou, "-" = nao submeteu nada.
void impressao_gabarito(EQUIPES &equipe){
    for(int i = 0; i < QNT_PROBLEMAS; i++){
        if(equipe.problemas[i].resolvido == 1){
            printf("    A");
        }
        else if(equipe.problemas[i].qnt_submissoes > 0){
            printf("    X");
        }
        else{
            printf("    -");
        }
    }
}

// Organiza as equipes em ordem decrescente de acertos.
// Empate em acertos: quem tem menos tempo fica na frente.
// Usa um bubble sort invertido e troca equipes e notas ao mesmo tempo, pra nao perder a correspondencia.
void organizacao_decrescente(EQUIPES (&equipe)[MAX_EQUIPES], int quantidade){
    int notas[MAX_EQUIPES];
    EQUIPES aux;
    int aux_int;

    for(int i = 0; i < quantidade; i++){    // guarda a quantidade de acertos de cada equipe
        notas[i] = conta_resolvidos(equipe[i]);
    }

    for(int j = 0; j < quantidade - 1; j++){
        int trocou = 0;                     // se terminar uma passada sem trocar, ja esta ordenado
        for(int i = 0; i < quantidade - 1 - j; i++){

            if(notas[i] < notas[i+1]){      // menos acertos desce
               aux = equipe[i];
               equipe[i] = equipe[i+1];
               equipe[i+1] = aux;

               aux_int = notas[i];          // troca a nota junto, senao ela deixa de bater com a equipe
               notas[i] = notas[i+1];
               notas[i+1] = aux_int;

               trocou = 1;
             }

             if(notas[i] == notas[i+1]) {   // empate em acertos: desempata pelo tempo
                 int tempo_e1 = tempo_total(equipe[i]);
                 int tempo_e2 = tempo_total(equipe[i+1]);
                 if(tempo_e1 > tempo_e2){   // tempo maior desce
                   aux = equipe[i];
                   equipe[i] = equipe[i+1];
                   equipe[i+1] = aux;

                   aux_int = notas[i];
                   notas[i] = notas[i+1];
                   notas[i+1] = aux_int;
                   trocou = 1;
                 }
             }
         }
         if(trocou == 0) break;     // utilizamos dessa otimizacao para parar o loop caso nao tenha ocorrido nenhuma troca
     }
}

// Mostra o placar: ordena primeiro e depois imprime uma linha por equipe.
void imprimir_placar(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade){
    organizacao_decrescente(equipes, quantidade);   // o placar sempre sai ordenado
    printf("\n%-20s | %-10s | %-10s | %s\n", "Nome da equipe", "Acertos", "Tempo", "Acertos e Erros de cada questao");

    for(int i = 0; i < quantidade; i++){
        int acertos = conta_resolvidos(equipes[i]);
        int tempo = tempo_total(equipes[i]);

        // o -20 / -10 alinha o texto a esquerda numa coluna de 20 / 10 caracteres
        printf("%-20s | %-10d | %-10d", equipes[i].nome_equipe, acertos, tempo);
        impressao_gabarito(equipes[i]);     // imprime A / X / - de cada problema
        printf("\n");
    }
}

// Menu principal. Fica em loop ate o usuario digitar 0.
// A quantidade de equipes e passada por referencia porque as funcoes de cadastro alteram ela.
void menu(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade){
    int opcao;

    do {
        printf("\n===== MARATONA DE PROGRAMACAO =====\n");
        printf("1. Cadastro de Equipe.\n");
        printf("2. Busca por Instituicao.\n");
        printf("3. Registro de Submissao.\n");
        printf("4. Apresentacao do Placar Atual.\n");
        printf("0. Sair.\n");
        printf("Escolha: ");

        // scanf devolve quantos itens conseguiu ler.
        // Se nao for 1, o usuario digitou letra: limpa o buffer e volta pro menu.
        if(scanf("%d", &opcao) != 1){
            printf("Opcao invalida!\n");
            limpar_buffer();
            opcao = -1;             // garante que nao sai do menu por acaso (evita -1 virar "sair")
            continue;
        }

        limpar_buffer();            // tira o Enter que sobrou do scanf

        switch(opcao){

            case 1:
                if(quantidade < MAX_EQUIPES){       // so cadastra se ainda tem espaco no vetor
                    cadastro_equipe(equipes, quantidade);
                } else {
                    printf("Limite de %d equipes atingido.\n", MAX_EQUIPES);
                }
                break;

            case 2:
                if(quantidade == 0){                // sem equipe cadastrada nao tem o que buscar
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    buscar_por_instituicao(equipes, quantidade);
                }
                break;

            case 3:     // aaqui temos a funcao de submissao, com tudo validado
                if(quantidade == 0){
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    realizar_submissao(equipes, quantidade);
                }
                break;

            case 4:     // aqui a funcao de imprimir o placar que juntou todas as outras funcoes de calculo e ordenacao
                if(quantidade == 0){
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    imprimir_placar(equipes, quantidade);
                }
                break;

            case 0:     // opcao de encerrar programa para se tornar mais facil para o usuario 
                printf("Encerrando o programa...\n");
                break;

            default:        // caso o usuario digite um numero que nao esta no menu
                printf("Opcao invalida! Escolha uma opcao do menu.\n");
                break;
        }

    } while(opcao != 0);
}

int main(){
    // vetor com ate 5000 equipes, ja zerado pra nao comecar com lixo de memoria
    EQUIPES equipes[MAX_EQUIPES] = {0};

    int quantidade = 0;   // quantas equipes ja foram cadastradas (tambem e o proximo indice livre)

    menu(equipes, quantidade);   // quantidade vai por referencia, o menu altera ela

    return 0;
}
