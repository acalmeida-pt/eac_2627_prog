Esta entrega encontra-se organizada em duas pastas principais:

1) Projeto/  -> Contém o código-fonte completo da aplicação, bem como os ficheiros necessários à sua compilação.
2) Executavel_Portable/ -> Contém a versão executável da aplicação (circuit_app.exe), acompanhada das bibliotecas dinâmicas necessárias à sua execução em ambiente Windows.
para poder abrir a app sem ir ao visual studio code

!!Nota Importante!!

Dependência do GNUplot

A aplicação recorre ao GNUplot exclusivamente para a geração e gravação de sinais em formato gráfico.

Por este motivo, para que a funcionalidade de exportação de sinais esteja totalmente operacional, é necessário que o GNUplot esteja instalado no sistema e acessível através da variável de ambiente PATH (comando gnuplot reconhecido na linha de comandos).

Caso o GNUplot não esteja instalado, a aplicação continuará a executar normalmente, mas a funcionalidade de gravação de sinais gráficos não estará disponível.