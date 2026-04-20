#include <ncurses.h>
#include <unistd.h>
#include <clocale>
#include "SystemMonitor.hpp"

// Funcao para desenhar a interface
void DesenharInterface(SystemMonitor& monitor)
{
   // Limpa a tela
   clear();

   // Titulo
   mvprintw(1, 2, "--- Monitor de Saude do Sistema ---");

   // Dados da CPU
   double UsoCpu = monitor.ObterUsoCpu();
   mvprintw(3, 2, "Uso de CPU: %.2f%%", UsoCpu);

   // Dados de Memoria
   long MemoriaTotal = monitor.ObterMemoriaTotal();
   long MemoriaLivre = monitor.ObterMemoriaLivre();
   long MemoriaUsada = MemoriaTotal - MemoriaLivre;
   mvprintw(4, 2, "Uso de RAM: %ld MB / %ld MB", MemoriaUsada, MemoriaTotal);

   // Dados de Temperatura
   double Temperatura = monitor.ObterTemperatura();
   if(Temperatura >= 0)
   {
      mvprintw(5, 2, "Temperatura: %.1f C", Temperatura);
   }
   else
   {
      mvprintw(5, 2, "Temperatura: N/A");
   }

   // Instrucao para sair
   mvprintw(7, 2, "Pressione 'q' para sair.");

   // Atualiza a tela real
   refresh();
}

int main()
{
   // Suporte a caracteres especiais
   setlocale(LC_ALL, "");

   // Inicializa o ncurses
   initscr();
   cbreak();
   noecho();
   curs_set(0);
   timeout(100); // Nao espera por tecla, apenas para o getch()

   SystemMonitor Monitor;

   // Loop principal
   while(true)
   {
      Monitor.LerDados();
      DesenharInterface(Monitor);

      // Espera 1 segundo antes de atualizar
      sleep(1);

      // Verifica se o usuario quer sair
      int Caractere = getch();
      if(Caractere == 'q' || Caractere == 'Q')
      {
         break;
      }
   }

   // Finaliza o ncurses
   endwin();

   return 0;
}
