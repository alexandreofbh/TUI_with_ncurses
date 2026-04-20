#include "SystemMonitor.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <numeric>

SystemMonitor::SystemMonitor()
{
   // Inicializa os valores anteriores da CPU para o primeiro calculo
   this->OciosoAnterior = 0;
   this->TotalAnterior = 0;
   this->MemoriaTotal = 0;
   this->MemoriaLivre = 0;
   this->Temperatura = 0.0;
   // Realiza uma leitura inicial para preencher os dados
   LerDados();
}

void SystemMonitor::LerDados()
{
   // Le todos os dados de hardware em uma unica chamada
   LerMemoriaRaw();
   LerTemperaturaRaw();
   // A leitura da CPU eh tratada no ObterUsoCpu para calcular o delta
}

double SystemMonitor::ObterUsoCpu()
{
   unsigned long long OciosoAtual, TotalAtual;
   LerUsoCpuRaw(OciosoAtual, TotalAtual);

   // Calcula a diferenca (delta) desde a ultima leitura
   unsigned long long DeltaOcioso = OciosoAtual - this->OciosoAnterior;
   unsigned long long DeltaTotal = TotalAtual - this->TotalAnterior;

   // Calcula o percentual de uso
   double UsoCpu = 0.0;
   if(DeltaTotal > 0)
   {
      UsoCpu = 100.0 * (1.0 - (double)DeltaOcioso / DeltaTotal);
   }

   // Atualiza os valores anteriores para o proximo calculo
   this->OciosoAnterior = OciosoAtual;
   this->TotalAnterior = TotalAtual;

   return UsoCpu;
}

long SystemMonitor::ObterMemoriaTotal()
{
   return this->MemoriaTotal;
}

long SystemMonitor::ObterMemoriaLivre()
{
   return this->MemoriaLivre;
}

double SystemMonitor::ObterTemperatura()
{
   return this->Temperatura;
}

void SystemMonitor::LerUsoCpuRaw(unsigned long long& Ocioso, unsigned long long& Total)
{
   std::ifstream Arquivo("/proc/stat");
   std::string Linha;
   std::getline(Arquivo, Linha);
   Arquivo.close();

   std::stringstream Stream(Linha);
   std::string CpuLabel;
   Stream >> CpuLabel;

   std::vector<unsigned long long> Tempos;
   unsigned long long Tempo;
   while(Stream >> Tempo)
   {
      Tempos.push_back(Tempo);
   }

   // Ocioso eh a quarta coluna (indice 3)
   Ocioso = Tempos.size() > 3 ? Tempos[3] : 0;
   // Total eh a soma de todos os tempos
   Total = std::accumulate(Tempos.begin(), Tempos.end(), 0ULL);
}

void SystemMonitor::LerMemoriaRaw()
{
   std::ifstream Arquivo("/proc/meminfo");
   std::string Linha;
   long MemTotal = 0;
   long MemLivre = 0;

   while(std::getline(Arquivo, Linha))
   {
      if(Linha.find("MemTotal:") != std::string::npos)
      {
         std::stringstream(Linha) >> Linha >> MemTotal;
      }
      if(Linha.find("MemAvailable:") != std::string::npos)
      {
         std::stringstream(Linha) >> Linha >> MemLivre;
      }
   }
   Arquivo.close();

   this->MemoriaTotal = MemTotal / 1024; // Converte para MB
   this->MemoriaLivre = MemLivre / 1024; // Converte para MB
}

void SystemMonitor::LerTemperaturaRaw()
{
   // Tenta ler a temperatura da zona termica 0, que eh a mais comum
   std::ifstream Arquivo("/sys/class/thermal/thermal_zone0/temp");
   if(!Arquivo.is_open())
   {
      this->Temperatura = -1.0; // Indica erro
      return;
   }

   long Temp;
   Arquivo >> Temp;
   Arquivo.close();

   // O valor no arquivo eh em mili-Celsius, converte para Celsius
   this->Temperatura = Temp / 1000.0;
}
