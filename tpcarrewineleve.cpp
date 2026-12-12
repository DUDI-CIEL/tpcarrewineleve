// TP9 POO carrés animés — Amaury Dudillieu Tison (BTS CIEL 1ère année)
// Point d'entrée de l'application Windows Forms (C++/CLI).
// Reconstruction du squelette absent de l'archive (voir README.md).
// Code NON compilé ni testé (pas d'environnement Windows/.NET disponible).

#include "Form1.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<System::String ^> ^args)
{
	// Activation des styles visuels de Windows XP et suivants
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	// Création de la fenêtre principale et démarrage de la boucle
	// de messages (le timer1 de Form1 anime les carrés).
	Application::Run(gcnew tpcarrewineleve::Form1());
	return 0;
}
