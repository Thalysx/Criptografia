/*
  Programa: Criptografia Simétrica (transcrito a partir do PDF)
  Autores: Daniel Thalys F. Oliveira et al.
  Observações:
   - Chave usada: "CcSegundoSemsTDE"
   - Ajustado para leitura/gravação binária (para guardar bytes resultantes da soma)
   - Arquivos esperados/padrão (conforme instruções do PDF):
       Para importar texto a ser criptografado:
         C:\Criptografia\arquivos\texto.txt
       Arquivo criptografado gerado:
         C:\Criptografia\arquivos_criptografados\criptografado.txt
   - Em sistemas Unix/Linux, adapte os caminhos (por exemplo, "./arquivos/texto.txt")
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXTO 100000

/* Chave global */
char CHAVE[] = "CcSegundoSemsTDE";
int TAM_CHAVE;

/* Buffers globais */
unsigned char TEXTO[MAX_TEXTO];
unsigned char TEXTO_CRIPT[MAX_TEXTO];
int TAM_TEXTO = 0;

/* Protótipos */
void Criptografar(void);
void Descriptografar(void);
void menu_criptografar(void);
void limpar_buffer_stdin(void);

/* Função para limpar stdin quando necessário */
void limpar_buffer_stdin(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Criptografa o conteúdo de TEXTO -> TEXTO_CRIPT e grava em arquivo */
void Criptografar(void){
    int pos_chave = 0;
    int i;
    FILE *arquivo;

    if (TAM_TEXTO <= 0){
        printf("Nenhum texto carregado para criptografar.\n");
        return;
    }

    /* Aplica a operação simples: byte_saida = (texto_byte + chave_byte) % 256 */
    for (i = 0; i < TAM_TEXTO; ++i){
        unsigned char texto_val = TEXTO[i];
        unsigned char chave_val = (unsigned char) CHAVE[pos_chave];
        unsigned char result = (unsigned char)((texto_val + chave_val) & 0xFF);
        TEXTO_CRIPT[i] = result;

        pos_chave++;
        if (pos_chave >= TAM_CHAVE) pos_chave = 0;
    }

    /* Grava arquivo criptografado em modo binário */
    arquivo = fopen("C:\\Criptografia\\arquivos_criptografados\\criptografado.txt", "wb");
    if (arquivo == NULL){
        /* Tenta criar no diretório local como fallback */
        printf("Não foi possível abrir o caminho padrão para gravação.\n");
        printf("Tentando gravar em './criptografado.txt' como alternativa...\n");
        arquivo = fopen("./criptografado.txt", "wb");
        if (arquivo == NULL){
            printf("Erro: não foi possível gravar o arquivo criptografado.\n");
            return;
        }
    }

    fwrite(TEXTO_CRIPT, 1, TAM_TEXTO, arquivo);
    fclose(arquivo);

    printf("Criptografia concluída com sucesso!\n");
    printf("Arquivo gravado em: C:\\Criptografia\\arquivos_criptografados\\criptografado.txt (ou ./criptografado.txt como fallback).\n\n");

    /* Exibe versão 'visível' da criptografia transformando bytes em valores decimais separados
       (opcional para visualização; pode ser comentado se não quiser) */
    printf("Primeiros 200 bytes (decimal) do conteúdo criptografado:\n");
    for (i = 0; i < TAM_TEXTO && i < 200; ++i){
        printf("%u ", (unsigned int)TEXTO_CRIPT[i]);
    }
    printf("\n\nPressione Enter para continuar...");
    getchar();
}

/* Lê o arquivo criptografado, descriptografa e mostra/escreve em ./descriptografado.txt */
void Descriptografar(void){
    FILE *arquivo;
    int pos_chave = 0;
    int idx = 0;
    int ch;

    /* Abre o arquivo criptografado */
    arquivo = fopen("C:\\Criptografia\\arquivos_criptografados\\criptografado.txt", "rb");
    if (arquivo == NULL){
        /* fallback para arquivo local */
        arquivo = fopen("./criptografado.txt", "rb");
        if (arquivo == NULL){
            printf("Erro: arquivo criptografado não encontrado nos caminhos esperados.\n");
            printf("Certifique-se de que 'criptografado.txt' exista em C:\\Criptografia\\arquivos_criptografados\\ ou no diretório atual.\n");
            printf("Pressione Enter para continuar...");
            getchar();
            return;
        }
    }

    /* Lê todo o arquivo criptografado em TEXTO_CRIPT */
    idx = 0;
    while ((ch = fgetc(arquivo)) != EOF && idx < MAX_TEXTO){
        TEXTO_CRIPT[idx++] = (unsigned char) ch;
    }
    fclose(arquivo);

    /* Descriptografa: texto = (criptografado - chave) & 0xFF */
    for (int i = 0; i < idx; ++i){
        unsigned char chave_val = (unsigned char) CHAVE[pos_chave];
        unsigned char orig = (unsigned char) ((int)TEXTO_CRIPT[i] - (int)chave_val);
        /* ajuste para wrap-around corretamente */
        TEXTO[i] = (unsigned char)(orig & 0xFF);
        pos_chave++;
        if (pos_chave >= TAM_CHAVE) pos_chave = 0;
    }
    TAM_TEXTO = idx;

    /* Grava arquivo descriptografado em modo binário/texto */
    arquivo = fopen("./descriptografado.txt", "wb");
    if (arquivo != NULL){
        fwrite(TEXTO, 1, TAM_TEXTO, arquivo);
        fclose(arquivo);
    }

    /* Exibe o conteúdo recuperado (até um limite para evitar flood) */
    printf("\nDescriptografado com sucesso! Conteúdo da mensagem (trecho):\n\n");

    /* Imprime como texto; caso contenha bytes não-imprimíveis, podem aparecer caracteres estranhos */
    for (int i = 0; i < TAM_TEXTO; ++i){
        putchar(TEXTO[i]);
    }
    printf("\n\nArquivo descriptografado salvo como './descriptografado.txt'.\n");
    printf("Pressione Enter para continuar...");
    getchar();
}

/* Menu para opção de criptografar: escrever mensagem ou importar arquivo */
void menu_criptografar(void){
    int opc;
    printf("\n| CRIPTOGRAFAR |\n\n");
    printf("1 - Escrever uma mensagem\n");
    printf("2 - Importar um arquivo .txt (deve estar em C:\\Criptografia\\arquivos\\texto.txt)\n");
    printf("0 - Voltar\n");
    printf("\nDigite sua opcao: ");
    if (scanf("%d", &opc) != 1){
        limpar_buffer_stdin();
        return;
    }
    limpar_buffer_stdin(); /* consome newline */

    if (opc == 1){
        /* Ler mensagem do usuário */
        printf("\nDigite a mensagem (max %d caracteres). Termine com ENTER:\n", MAX_TEXTO - 1);
        if (fgets((char*)TEXTO, MAX_TEXTO, stdin) == NULL){
            printf("Erro ao ler a mensagem.\n");
            return;
        }
        /* remove newline final se presente */
        TAM_TEXTO = (int)strlen((char*)TEXTO);
        if (TAM_TEXTO > 0 && TEXTO[TAM_TEXTO - 1] == '\n'){
            TEXTO[TAM_TEXTO - 1] = '\0';
            TAM_TEXTO--;
        }
        Criptografar();
    } else if (opc == 2){
        /* Importa arquivo padrão */
        FILE *f = fopen("C:\\Criptografia\\arquivos\\texto.txt", "rb");
        if (f == NULL){
            printf("Arquivo de importação não encontrado em C:\\Criptografia\\arquivos\\texto.txt\n");
            printf("Tente colocar o arquivo no caminho indicado e pressione Enter quando estiver pronto.\n");
            printf("Pressione Enter para continuar...");
            getchar();
            return;
        }
        /* Lê conteúdo do arquivo */
        TAM_TEXTO = 0;
        int c;
        while ((c = fgetc(f)) != EOF && TAM_TEXTO < MAX_TEXTO){
            TEXTO[TAM_TEXTO++] = (unsigned char)c;
        }
        fclose(f);
        printf("Arquivo importado com sucesso (tamanho %d bytes).\n", TAM_TEXTO);
        Criptografar();
    } else {
        /* voltar */
        return;
    }
}

/* Função principal com menu */
int main(void){
    int opc;
    TAM_CHAVE = (int)strlen(CHAVE);

    while (1){
        printf("\n==== CRIPTOGRAFIA SIMETRICA (interface simples) ====\n");
        printf("1 - Criptografar uma mensagem\n");
        printf("2 - Ler um arquivo (descriptografar)\n");
        printf("3 - Mostrar chave (debug)\n");
        printf("0 - Sair\n");
        printf("\nDigite sua opcao: ");
        if (scanf("%d", &opc) != 1){
            limpar_buffer_stdin();
            continue;
        }
        limpar_buffer_stdin();

        if (opc == 1){
            menu_criptografar();
        } else if (opc == 2){
            Descriptografar();
        } else if (opc == 3){
            printf("Chave atual: %s (tamanho %d)\n", CHAVE, TAM_CHAVE);
            printf("Pressione Enter para continuar...");
            getchar();
        } else if (opc == 0){
            printf("Saindo...\n");
            break;
        } else {
            printf("Opcao invalida. Tente novamente.\n");
        }
    }

    return 0;
}
