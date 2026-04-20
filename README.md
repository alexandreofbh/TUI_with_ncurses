_Este projeto foi totalmente gerado por IA._

# System Monitor TUI

Um programa TUI (Text User Interface) para Linux, feito em C++, que monitora em tempo real a saúde da máquina, exibindo a carga de CPU, o uso de memória RAM e a temperatura do sistema.

## Funcionalidades

- **Carga de CPU**: Exibe o uso de processamento em porcentagem.
- **Uso de Memória**: Mostra a quantidade de RAM total, livre e em uso.
- **Temperatura**: Apresenta a temperatura da principal zona térmica do sistema.
- **Atualização em Tempo Real**: As informações são atualizadas na tela a cada segundo.

## Dependências

Para compilar e executar este projeto, você precisará da biblioteca de desenvolvimento `ncurses`.

- Em sistemas baseados em Debian/Ubuntu, instale com:
  ```bash
  sudo apt-get install libncurses5-dev libncursesw5-dev
  ```

- Em sistemas baseados em Fedora/CentOS, instale com:
  ```bash
  sudo yum install ncurses-devel
  ```

## Compilação

O projeto utiliza um `Makefile` para simplificar o processo. Para compilar, basta executar o comando `make` no diretório raiz do projeto:

```bash
make
```

Isso irá gerar um executável chamado `SystemMonitor`.

## Execução

Após a compilação, execute o programa com:

```bash
./SystemMonitor
```

O TUI será iniciado, mostrando as informações do sistema.
