# Dockerfile para Aula de Sockets em C 

# 1. Imagem Base
FROM ubuntu:22.04

# 2. Rótulos
LABEL author="Tomps"
LABEL description="Ambiente para aula de sockets em C com GCC"

# 3. Instalação de Dependências (como root)
#    Adicionamos 'sudo' que é necessário para a configuração do novo usuário.
RUN apt-get update && \
    apt-get install -y gcc sudo && \
    rm -rf /var/lib/apt/lists/*

# 4. Etapa de Configuração de Usuário Dinâmico (Sincronizado com o Host)
ARG USERNAME=aluno
ARG USER_UID=1000
ARG USER_GID=$USER_UID

# Cria o grupo e o usuário com os UIDs/GIDs passados na build
RUN groupadd --gid $USER_GID $USERNAME \
    && useradd --uid $USER_UID --gid $USER_GID -m $USERNAME \
    # Adiciona o novo usuário ao grupo sudoers sem precisar de senha
    && echo "$USERNAME ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers.d/$USERNAME \
    && chmod 0440 /etc/sudoers.d/$USERNAME

# 5. Mudar para o novo usuário não-root
USER $USERNAME

# 6. Definir o Diretório de Trabalho
#    Ajustado para usar o nome de usuário dinâmico
WORKDIR /home/$USERNAME/aula

# 7. Comando Padrão
CMD ["/bin/bash"]