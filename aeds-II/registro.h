#ifndef REGISTRO_H
#define REGISTRO_H

// Tipo compartilhado para chaves numéricas das estruturas de AEDS II.
typedef int Chave;

// Registro compartilhado pelas estruturas que armazenam uma chave numérica
typedef struct Registro {
  Chave chave;
} Registro;

#endif