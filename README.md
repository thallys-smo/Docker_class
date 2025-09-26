# Exemplos de Comunicação com Sockets em C

Este repositório contém diferentes exemplos de aplicações cliente-servidor em C, demonstrando comunicação com sockets usando os protocolos TCP e UDP, com implementações single-thread (monothread) e multi-thread.

O método recomendado para compilar e executar estes exemplos é usando o ambiente Docker fornecido, que garante a compatibilidade e evita problemas de permissão.

## Estrutura do Projeto

```
.
├── Dockerfile
└── Protocolos de Comunicacao/
    ├── monothread/
    │   ├── TCP/
    │   └── UDP/
    ├── multithreads1/
    └── multithreads2/
```

## Como Compilar e Executar (Método Recomendado: Docker)

Este método utiliza o `Dockerfile` do projeto para criar um ambiente Ubuntu isolado com GCC e as permissões de usuário já sincronizadas com as da sua máquina.

### Pré-requisitos
* Docker instalado e em execução.
* Estar em um sistema operacional tipo Unix (Linux, macOS) para usar os comandos `id -u` e `id -g`.

### Passo 1: Construir a Imagem do Ambiente
Primeiro, construa a imagem Docker a partir do `Dockerfile`. Este comando precisa ser executado apenas uma vez (ou sempre que o `Dockerfile` for alterado).

**Execute este comando na raiz do projeto (ex: na pasta `Docker_class`):**

```bash
docker build -t aula-sockets .
```

### Passo 2: Iniciar o Contêiner Interativo
Agora, inicie um contêiner a partir da imagem que você acabou de criar. Este comando irá mapear a sua pasta de códigos para dentro do contêiner e lhe dará um terminal interativo.

```bash
docker run -it --rm --name lab-aula -v "./Protocolos de Comunicacao:/home/hostuser/aula" aula-sockets
```
Após executar, seu terminal estará **dentro do contêiner**, no diretório `/home/hostuser/aula`, pronto para trabalhar.

### Passo 3: Compilar e Rodar os Exemplos (Dentro do Contêiner)
Uma vez dentro do contêiner, o processo para compilar e rodar é simples.

**IMPORTANTE:** Para cada exemplo, você precisará de **dois terminais**.
* **Terminal 1:** O que você já abriu com o comando `docker run`. Use-o para o servidor.
* **Terminal 2:** Abra uma **nova janela de terminal no seu computador** e entre no mesmo contêiner com o comando:
  ```bash
  docker exec -it lab-aula /bin/bash
  ```
  Use este segundo terminal para o cliente.

---

#### **Exemplo 1: Monothread TCP**

* **Compilação (em qualquer um dos terminais):**