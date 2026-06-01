# Constructor Inline Header

Este projeto fornece um cabeçalho `constructor.h` que implementa duas estruturas de dados (`_b` e `_c`) com rotinas de criação e destruição embutidas como `static inline`.

## Como funciona

- `struct _a` descreve um campo gerenciado com um estado de memória (`STACKED_P`, `MALLOCED_P`, `INSTANCE_P`, `ERROR_p`).
- `struct _b` mantém três campos de ponteiro (`_p0`, `_p1`, `_p2`) e um par de funções:
  - `new_p` para alocar ou atribuir dados ao campo correto
  - `delete_p` para liberar ou resetar cada campo corretamente
- `struct _c` contém um campo `_p0` e um ponteiro para `struct _b` (`_b0`).
- A alocação com `new_struct_c()` cria automaticamente uma instância interna de `struct _b` e marca a referência como `INSTANCE_P`.

## Uso

Inclua o cabeçalho no seu código-fonte e chame as funções diretamente.

```c
#include "constructor.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct _c *obj = new_struct_c();
    if (!obj)
        return 1;

    /* Atribui uma string empilhada para o campo de _c */
    obj->_p0 = obj->new_p(obj, (u_char *)"Meu Nome:", 0, &obj->_p0);

    /* Atribui strings a _b0 */
    obj->_b0->_p0 = obj->_b0->new_p(obj->_b0, (u_char *)"Alessandro", 0, &obj->_b0->_p0);
    obj->_b0->_p1 = obj->_b0->new_p(obj->_b0, 0, 6, &obj->_b0->_p1);
    memcpy(obj->_b0->_p1, "Gomes", 6);
    obj->_b0->_p2 = obj->_b0->new_p(obj->_b0, 0, 9, &obj->_b0->_p2);
    memcpy(obj->_b0->_p2, "Silveira", 9);

    printf("%s\n\t%s %s %s.\n", obj->_p0, obj->_b0->_p0, obj->_b0->_p1, obj->_b0->_p2);

    delete_struct_c(obj);
    return 0;
}
```

## Observações

- `new_p` aceita um ponteiro de dados `_d`. Se `_d` for não-nulo, o campo recebe um valor "stacked".
- Se `_d` for nulo e `__siz` for maior que zero, a função aloca memória com `malloc`.
- `delete_struct_c()` e `delete_struct_b()` liberam corretamente todos os dados alocados e instâncias.

## Arquivos

- `constructor.h`: implementação inline das rotinas de construtor/destrutor.
- `NsVHy7ug.c`: exemplo de uso original com `main` de teste.
