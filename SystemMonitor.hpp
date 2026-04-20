#ifndef SYSTEMMONITOR_HPP
#define SYSTEMMONITOR_HPP

#include <string>
#include <vector>

class SystemMonitor
{
public:
   SystemMonitor();
   void LerDados();

   double ObterUsoCpu();
   long ObterMemoriaTotal();
   long ObterMemoriaLivre();
   double ObterTemperatura();

private:
   // Funcoes para ler dados brutos do sistema
   void LerUsoCpuRaw(unsigned long long& Ocioso, unsigned long long& Total);
   void LerMemoriaRaw();
   void LerTemperaturaRaw();

   // Variaveis de CPU
   unsigned long long OciosoAnterior, TotalAnterior;

   // Variaveis de Memoria
   long MemoriaTotal;
   long MemoriaLivre;

   // Variavel de Temperatura
   double Temperatura;
};

#endif // SYSTEMMONITOR_HPP
