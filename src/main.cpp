#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_EQUIPES 5000 
#define QNT_PROBLEMAS 14
#define QNT_INTEGRANTES 3
#define EQUIPE_INSTITUICAO 50
#define NOME_INTEGRANTE 100

// Guarda o desempenho de uma equipe em UM problema
typedef struct {
  int resolvido;       // indica se o problema foi resolvido 1 = sim, 0 = nao
  int minutos;         // minuto da submissao que resolveu 0 se nao resolveu
  int qnt_submissoes;  // quantidade de submissoes contadas
} DESEMPENHO;

// Guarda todos os dados de uma equipe
typedef struct {
  char nome_equipe[EQUIPE_INSTITUICAO + 1];
  char instituicao_origem[EQUIPE_INSTITUICAO + 1];
  char nome_integrantes[QNT_INTEGRANTES][NOME_INTEGRANTE + 1];
  DESEMPENHO problemas[QNT_PROBLEMAS];
} EQUIPES;


// isso aqui sao prototipos de funcoes, avisam ao compilador que elas existem
// e deixam a gente usar elas antes de serem definidas

void limpar_nova_linha(char s[]); // limpa o '\n' que o fgets guarda                         
void limpar_buffer();  // limpa o que sobrou no buffer apos scanf

int nome_pessoa_valido(const char nome[]);                // valida o nome de um integrante
int nome_equipe_instituicao_valido(const char nome[]);    // valida nome da equipe ou da instituicao

void dados_equipe(EQUIPES &equipe);
void cadastro_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade);
int buscar_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade, const char nome[]);

int veredito_valido(const char veredito[]);
void registrar_submissao(EQUIPES &equipe, char problema, int tempo, const char veredito[]);
void realizar_submissao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

void buscar_por_instituicao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

void menu(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade);

int tempo_total(EQUIPES &equipe);

int conta_resolvidos (EQUIPES &equipe);

void impressao_gabarito( EQUIPES &equipe );

void organizacao_decrescente(EQUIPES (&equipe)[MAX_EQUIPES], int quantidade);

void imprimir_placar(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade);

// Remove o '\n' que o fgets guarda no final da string lida
void limpar_nova_linha(char s[]){
  for(int k = 0; s[k] != '\0'; k++){          // percorre a string ate chegar no fim ('\0')
    if(s[k] == '\n'){ s[k] = '\0'; break; }   // encontrando '\n', troca por '\0' e para o laco
  }
}

// Limpa o que ficou no buffer de entrada depois de um scanf
// A gente usa fgets com scanf , tem que ter isso (fflush ta com comportamento indefinido)
void limpar_buffer(){
  int lixo;
  while ((lixo = getchar()) != '\n' && lixo != EOF);
}


// Validacao do nome de pessoa: so letra, espaco, hifen e apostrofo, com nome e sobrenome
int nome_pessoa_valido(const char nome[]){
  int tamanho = strlen(nome);
  if(tamanho < 5 || tamanho > NOME_INTEGRANTE) return 0;        // fora do limite de 5 a 100 caracteres
  if(nome[0] == ' ' || nome[tamanho - 1] == ' ') return 0;      // nao pode comecar nem terminar com espaco

  int tem_espaco = 0;         // vira 1 quando encontra o primeiro espaco
  int tem_letra_antes = 0;    // letra antes do espaco (nome)
  int tem_letra_depois = 0;   // letra depois do espaco (sobrenome)

  for(int i = 0; i < tamanho; i++){
    char c = nome[i];
    if(!(isalpha(c) || c == ' ' || c == '-' || c == '\'')){
      return 0;                                // caractere nao permitido
    }
    if(c == ' ') tem_espaco = 1;
    else if(isalpha(c)){
      if(!tem_espaco) tem_letra_antes = 1;
      else tem_letra_depois = 1;
    }
  }

  return (tem_espaco && tem_letra_antes && tem_letra_depois);
}

// Validacao do nome da equipe / instituicao: de 1 a 50 caracteres
int nome_equipe_instituicao_valido(const char nome[]){
  int tamanho = strlen(nome);
  return (tamanho >= 1 && tamanho <= EQUIPE_INSTITUICAO);
}

// Le e valida nome da equipe, instituicao e os 3 integrantes
void dados_equipe(EQUIPES &equipe){

  // 1. Valida EQUIPE
  do{
    printf("Digite o nome da equipe (max %d caracteres):\n", EQUIPE_INSTITUICAO);
    fgets(equipe.nome_equipe, sizeof(equipe.nome_equipe), stdin);
    limpar_nova_linha(equipe.nome_equipe);
    if(!nome_equipe_instituicao_valido(equipe.nome_equipe))
      printf("Nome da equipe deve ter 1 a %d caracteres!\n", EQUIPE_INSTITUICAO);
  } while(!nome_equipe_instituicao_valido(equipe.nome_equipe));


  // 2. Valida INSTITUICAO
  do{
    printf("Digite a instituicao de origem (max %d caracteres):\n", EQUIPE_INSTITUICAO);
    fgets(equipe.instituicao_origem, sizeof(equipe.instituicao_origem), stdin);
    limpar_nova_linha(equipe.instituicao_origem);
    if(!nome_equipe_instituicao_valido(equipe.instituicao_origem))
      printf("Instituicao deve ter 1 a %d caracteres!\n", EQUIPE_INSTITUICAO);
  } while(!nome_equipe_instituicao_valido(equipe.instituicao_origem));


  // 3. Valida os 3 INTEGRANTES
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


void cadastro_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int &quantidade) {

    EQUIPES nova_equipe = {0}; // zera tudo sem precisar de funcao
    dados_equipe(nova_equipe);
    int indice = buscar_equipe(equipes, quantidade, nova_equipe.nome_equipe);

    if (indice != -1) { // Equipe ja existe
        char resposta[10];

        printf("Essa equipe ja existe.\n");
        printf("Deseja atualizar seus dados? (S/N): ");
        fgets(resposta, sizeof(resposta), stdin);
        limpar_nova_linha(resposta);

        // Verifica se digitou 's' ou 'S' (e apenas 1 letra)
        if (toupper(resposta[0]) == 'S' && resposta[1] == '\0') {
            strcpy(equipes[indice].instituicao_origem, nova_equipe.instituicao_origem);

            for (int i = 0; i < QNT_INTEGRANTES; i++) {
                strcpy(equipes[indice].nome_integrantes[i], nova_equipe.nome_integrantes[i]);
            }
            
            for(int i = 0; i < QNT_PROBLEMAS; i++) {        //escolhemos zerar o desempenho da equipe atualizada
                equipes[indice].problemas[i] = nova_equipe.problemas[i];
            }

            printf("Equipe atualizada com sucesso!\n");
        } else {
            printf("Atualizacao cancelada.\n");
        }

        return;
    }

    // Se a equipe nao existe, salva no vetor principal
    equipes[quantidade] = nova_equipe;
    quantidade++;
    printf("Equipe cadastrada com sucesso!\n");
}


// Procura uma equipe pelo nome e devolve a posicao dela no vetor (ou -1 se nao existir)
int buscar_equipe(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade, const char nome[]){

  for(int i = 0; i < quantidade; i++){
    if(strcmp(equipes[i].nome_equipe, nome) == 0){
      return i;
    }
  }

  return -1;
}



// devolve 1 se o veredito for uma das 5 siglas permitidas, e 0 caso contrario
int veredito_valido(const char veredito[]){
  return (strcmp(veredito, "AC") == 0 || strcmp(veredito, "PE") == 0 ||
          strcmp(veredito, "MLE") == 0 || strcmp(veredito, "TLE") == 0 ||
          strcmp(veredito, "WA") == 0);
}



void realizar_submissao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade) {

    char nome[EQUIPE_INSTITUICAO + 1], veredito[100], problema;
    int indice, tempo;

    // 1. Procura equipe
    while (1) {
        printf("Digite o nome da equipe:\n");
        fgets(nome, sizeof(nome), stdin);
        limpar_nova_linha(nome);
        

        indice = buscar_equipe(equipes, quantidade, nome);
        if (indice != -1) break;
        printf("Equipe nao encontrada! Tente novamente.\n");
    }
    printf("Equipe encontrada!\n");

    // 2. Le o problema (aceita 'a'..'n' ou 'A'..'N')
    while (1) {
        printf("Digite o problema (A ate N):\n");
        int lidos = scanf(" %c", &problema);
        limpar_buffer();

        problema = toupper(problema);
        if (lidos == 1 && problema >= 'A' && problema <= 'N') break;
        printf("Problema invalido!\n");
    }

    // 3. Le o tempo (>= 0)
    while (1) {
        printf("Digite o tempo:\n");
        int lidos = scanf("%d", &tempo);
        limpar_buffer();

        if (lidos == 1 && tempo >= 0) break;
        printf("Tempo invalido!\n");
    }

    // 4. Le o veredito (aceita minusculas e converte para maiusculas)
    while (1) {
        printf("Digite o veredito (AC, PE, MLE, TLE ou WA):\n");
        fgets(veredito, sizeof(veredito), stdin);
        limpar_nova_linha(veredito);

        for (int i = 0; veredito[i] != '\0'; i++) {
            veredito[i] = toupper(veredito[i]);
        }

        if (veredito_valido(veredito)) break;
        printf("Veredito invalido!\n");
    }

    registrar_submissao(equipes[indice], problema, tempo, veredito);
}



// Registra a submissao no desempenho da equipe
void registrar_submissao(EQUIPES &equipe, char problema, int tempo, const char veredito[]){

    int posicao = problema - 'A';   // A vira 0, B vira 1, ..., N vira 13

    if(equipe.problemas[posicao].resolvido == 1) {
        printf("Problema ja resolvido, submissao ignorada.\n");
        return;    
    };   // ja resolvido: ignora a submissao

    equipe.problemas[posicao].qnt_submissoes++;            // ainda nao resolvido: conta +1

    if(strcmp(veredito, "AC") == 0 || strcmp(veredito, "PE") == 0){   // AC e PE sao os aceitos
      equipe.problemas[posicao].resolvido = 1;
      equipe.problemas[posicao].minutos = tempo;
    }

    printf("Submissao registrada com sucesso!\n");
}



// Busca todas as equipes de uma instituicao e apresenta em ordem alfabetica
void buscar_por_instituicao(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade){

    char instituicao[EQUIPE_INSTITUICAO + 1];
    int indices[MAX_EQUIPES];       // guarda so as posicoes das equipes encontradas
    int encontrados = 0;

    // Leitura da instituicao
    do {
        printf("Digite a instituicao (1 a %d caracteres):\n", EQUIPE_INSTITUICAO);

        if(fgets(instituicao, sizeof(instituicao), stdin) == NULL){
            return;
        }

        limpar_nova_linha(instituicao);

        if(!nome_equipe_instituicao_valido(instituicao)){
            printf("Instituicao invalida: use de 1 a %d caracteres.\n", EQUIPE_INSTITUICAO);
        }

    } while(!nome_equipe_instituicao_valido(instituicao));

    // Procura as equipes da instituicao
    for(int i = 0; i < quantidade; i++){
        if(strcmp(equipes[i].instituicao_origem, instituicao) == 0){
            indices[encontrados] = i;
            encontrados++;
        }
    }

    if(encontrados == 0){
        printf("Nenhuma equipe dessa instituicao.\n");
        return;
    }

    // Ordena os indices pelo nome das equipes (sem mexer no vetor original)
    for(int i = 0; i < encontrados - 1; i++){
        for(int j = 0; j < encontrados - i - 1; j++){
            if(strcmp(equipes[indices[j]].nome_equipe,
                equipes[indices[j + 1]].nome_equipe) > 0){
                int aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    // Apresenta as equipes encontradas
    for(int i = 0; i < encontrados; i++){
        int e = indices[i];

        printf("\nEquipe: %s\n", equipes[e].nome_equipe);
        for(int k = 0; k < QNT_INTEGRANTES; k++){
            printf("Integrante %d: %s\n", k + 1, equipes[e].nome_integrantes[k]);
        }
    }
}

//calcula o tempo de cada equipe
int tempo_total(EQUIPES &equipe){
    int total = 0;
    for(int i=0; i< QNT_PROBLEMAS; i++){
        if(equipe.problemas[i].resolvido == 1){
            total += equipe.problemas [i].minutos; // adiciona o tempo
            total += (equipe.problemas[i].qnt_submissoes - 1 ) * 5;
        }
    }
    return total;
}

//calcula a quantidade de problemas resolvidos
int conta_resolvidos (EQUIPES &equipe){
    int total = 0;
        for(int i = 0; i < QNT_PROBLEMAS; i++) {
            if(equipe.problemas[i].resolvido == 1) {
                total++;
            }
        }
        return total;
}

void impressao_gabarito( EQUIPES &equipe ){ //verifica cada questao e imprime o resultado correspondente
    for(int i = 0; i < QNT_PROBLEMAS; i++){
        if( equipe.problemas[i].resolvido == 1 ){
            printf("    A");
        }
        else if(equipe.problemas[i].qnt_submissoes > 0 ){
            printf("    X");
        }
        else{
            printf("    -");
        }
    }
}

//organiza as equipes por ordem decrescente de acordo com a nota, e desempata por tempo se necessário
void organizacao_decrescente(EQUIPES (&equipe)[MAX_EQUIPES], int quantidade){
    int notas[MAX_EQUIPES];
    EQUIPES aux;
    int aux_int;
    
    for(int i = 0; i < quantidade; i++){ //salva as notas em um vetor
        notas[i] = conta_resolvidos(equipe[i]);
    } 
    for(int j = 0; j < quantidade - 1; j++){ //bubblesort pra alterar a posicao das equipes e das notas dentdo de seus respectivos vetores, simultaneamente
        int trocou = 0;
        for(int i = 0; i < quantidade - 1 - j; i++){
            if( notas[i] < notas[i+1]){//troca se a nota for  menor
               aux = equipe[i];
               equipe[i] = equipe[i+1];
               equipe[i+1] = aux;
           
               aux_int = notas[i];
               notas[i] = notas[i+1];
               notas[i+1] = aux_int;
               
               trocou = 1;
             }
             if( notas[i] == notas[i + 1 ]) {//se a nota empatar
                 int tempo_e1 = tempo_total(equipe[i]);
                 int tempo_e2 = tempo_total(equipe[i + 1]);
                 if(tempo_e1 > tempo_e2){//troca de acordo com o tempo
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
         if(trocou == 0) break;
     }
}

void imprimir_placar(EQUIPES (&equipes)[MAX_EQUIPES], int quantidade){
    organizacao_decrescente(equipes, quantidade); //chama uma funcao pra organizar as equipes
    printf("\n%-20s | %-10s | %-10s | %s\n", "Nome da equipe", "Acertos", "Tempo", "Acertos e Erros de cada questao");
    
    for(int i = 0; i < quantidade; i++){ //laço que imprime cada linha da tabela
        int acertos = conta_resolvidos(equipes[i]);
        int tempo = tempo_total(equipes[i]);
        
        printf("%-20s | %-10d | %-10d", equipes[i].nome_equipe, acertos, tempo);
        impressao_gabarito(equipes[i]);
        printf("\n");
    }
}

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

        if(scanf("%d", &opcao) != 1){
            printf("Opcao invalida!\n");
            limpar_buffer();
            opcao = -1;             // garante que nao sai do menu por acaso
            continue;
        }

        limpar_buffer();

        switch(opcao){

            case 1:
                if(quantidade < MAX_EQUIPES){
                    cadastro_equipe(equipes, quantidade);
                } else {
                    printf("Limite de %d equipes atingido.\n", MAX_EQUIPES);
                }
                break;

            case 2:
                if(quantidade == 0){
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    buscar_por_instituicao(equipes, quantidade);
                }
                break;

            case 3:
                if(quantidade == 0){
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    realizar_submissao(equipes, quantidade);
                }
                break;

            case 4:
                if(quantidade == 0){
                    printf("Nenhuma equipe cadastrada!\n");
                } else {
                    imprimir_placar(equipes, quantidade);
                }
                break;

            case 0:
                printf("Encerrando o programa...\n");
                break;

            default:
                printf("Opcao invalida! Escolha uma opcao do menu.\n");
                break;
        }

    } while(opcao != 0);
}


int main(){
    EQUIPES equipes[MAX_EQUIPES] = {0};   // vetor com ate 5000 equipes e zerei ele para nao ter lixo 
                                          // tirei a funcao de zerar (nao tinha lembrado disso)


    int quantidade = 0;                   // quantas equipes ja foram cadastradas

    menu(equipes, quantidade);

    return 0;
}
