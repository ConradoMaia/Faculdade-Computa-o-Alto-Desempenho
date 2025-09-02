/* 
 * Grupo: Conrado Maia, Gabriel Figueiredo e Julia Oliveira Martins
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

float soma_total_anual = 0;
int leituras_total_anual = 0;
pthread_mutex_t mutex;

typedef struct {
  char *nome_arquivo;
  int mes_idx;
} thread_params;

/*
 * Função que será executada por cada thread. Ela realiza a leitura de um
 * arquivo de temperaturas, calcula a média daquele mês e atualiza o total
 * anual de forma segura. O parâmetro "params" é uma referência para a
 * estrutura que contém o nome do arquivo e o número do mês a ser processado.
 */
void *processar_mes_thread(void *params) {
  thread_params *p = (thread_params *)params;
  FILE *arq_ref;
  int i, count = 0;
  float sum = 0, avg;
  char line_read[20];

  arq_ref = fopen(p->nome_arquivo, "r");
  while (fgets(line_read, 20, arq_ref)) {
    sum += atof(line_read);
    count++;
  }
  fclose(arq_ref);

  avg = sum / count;
  printf("mes %d -> %.1f\n", p->mes_idx + 1, avg);

  pthread_mutex_lock(&mutex);
  soma_total_anual += sum;
  leituras_total_anual += count;
  pthread_mutex_unlock(&mutex);

  free(p);
  return NULL;
}

/*
 * Função principal que fará a leitura dos doze arquivos de temperatura,
 * cada um contendo as leituras referentes a um dos meses do ano. Para
 * cada mês, o programa invoca a função de leitura do arquivo. Em seguida,
 * realiza o cálculo da média mensal de temperatura e a imprime.
 */
int main() {
  char *arquivos_temp[] = {"01.txt", "02.txt", "03.txt", "04.txt",
                           "05.txt", "06.txt", "07.txt", "08.txt",
                           "09.txt", "10.txt", "11.txt", "12.txt"};
  int arquivos_temp_quant = 12;
  int ai;
  pthread_t t_list[arquivos_temp_quant];

  pthread_mutex_init(&mutex, NULL);
  printf("calculando...\n");

  for (ai = 0; ai < arquivos_temp_quant; ai++) {
    thread_params *p = malloc(sizeof(thread_params));
    p->nome_arquivo = arquivos_temp[ai];
    p->mes_idx = ai;
    pthread_create(&t_list[ai], NULL, processar_mes_thread, p);
  }

  for (ai = 0; ai < arquivos_temp_quant; ai++) {
    pthread_join(t_list[ai], NULL);
  }

  float avg_anual = soma_total_anual / leituras_total_anual;
  printf("finalizado.\n");
  printf("\n a media do ano todo foi: %.1f\n", avg_anual);

  pthread_mutex_destroy(&mutex);
  return 0;
}