#pragma once
// TP9 POO carrés animés — Amaury Dudillieu Tison (BTS CIEL 1ère année)
// Fenêtre principale (Windows Forms, C++/CLI), questions 10 à 16.
//
// RECONSTRUCTION : le squelette « tpcarrewineleve » de l'enseignant
// n'était pas dans l'archive reçue. Ce fichier recrée donc l'équivalent
// décrit par l'énoncé : un carré « pcarre1 », un timer « timer1 »
// déclenché toutes les 25 ms, les attributs « largeur »/« hauteur »
// (zone client), puis les ajouts des Q14 (2e carré), Q15 (tableau de
// carrés aléatoires) et Q16 (flèches du clavier).
// Code NON compilé ni testé (pas d'environnement Windows/.NET disponible).

#include "CCarre.h"

namespace tpcarrewineleve {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();

			// Attributs de la zone client (Q13), mis à jour au
			// redimensionnement par Form1_Resize.
			largeur = this->ClientSize.Width;
			hauteur = this->ClientSize.Height;

			// Question 10 : position et taille de pcarre1 via les setters.
			pcarre1 = gcnew CCarre();
			pcarre1->Setsx(50);
			pcarre1->Setsy(30);
			pcarre1->SetCote(60);
			pcarre1->SetCouleur(Color::Red);
			pcarre1->SetVitesse(2, 2);

			// Question 14 : deuxième carré, taille et couleur différentes.
			pcarre2 = gcnew CCarre(200, 120, 35);
			pcarre2->SetCouleur(Color::Blue);
			pcarre2->SetVitesse(-3, 1);

			// Question 15 : tableau de carrés initialisés au hasard
			// (couleur, position, vitesse) avec la classe Random.
			int nbcarre = 8;
			tabCarre = gcnew array<CCarre ^>(nbcarre);
			Random ^rand = gcnew Random();
			for (int i = 0; i < nbcarre; i++)
			{
				tabCarre[i] = gcnew CCarre();
				tabCarre[i]->Setsx(rand->Next(largeur - 40));
				tabCarre[i]->Setsy(rand->Next(hauteur - 40));
				tabCarre[i]->SetCote(15 + rand->Next(45));	// 15 à 59 px
				// Vitesse entre -4 et +4, jamais nulle sur les deux axes
				int vx = rand->Next(9) - 4;
				int vy = rand->Next(9) - 4;
				if (vx == 0) vx = 1;
				if (vy == 0) vy = 1;
				tabCarre[i]->SetVitesse(vx, vy);
				tabCarre[i]->SetCouleur(Color::FromArgb(
					rand->Next(256), rand->Next(256), rand->Next(256)));
			}
		}

	protected:
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// Carrés animés
		CCarre ^pcarre1;				// Q10/Q11/Q12/Q13, piloté au clavier (Q16)
		CCarre ^pcarre2;				// Q14
		array<CCarre ^> ^tabCarre;		// Q15
		// Dimensions de la zone client (Q13)
		int largeur;
		int hauteur;

		System::Windows::Forms::Timer ^timer1;
		System::ComponentModel::IContainer ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = gcnew System::ComponentModel::Container();
			this->timer1 = gcnew System::Windows::Forms::Timer(this->components);
			this->SuspendLayout();
			//
			// timer1 : tick toutes les 25 ms (énoncé §3)
			//
			this->timer1->Enabled = true;
			this->timer1->Interval = 25;
			this->timer1->Tick += gcnew System::EventHandler(this, &Form1::timer1_Tick);
			//
			// Form1
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(640, 480);
			this->DoubleBuffered = true;
			this->KeyPreview = true;	// pour recevoir les flèches (Q16)
			this->Name = L"Form1";
			this->Text = L"TP9 - Carrés animés";
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form1::Form1_KeyDown);
			this->Resize += gcnew System::EventHandler(this, &Form1::Form1_Resize);
			this->ResumeLayout(false);
		}
#pragma endregion

		// Mise à jour de largeur/hauteur quand la fenêtre change de
		// taille à la souris (vérification demandée en Q13).
		System::Void Form1_Resize(System::Object ^sender, System::EventArgs ^e)
		{
			largeur = this->ClientSize.Width;
			hauteur = this->ClientSize.Height;
			this->Invalidate();
		}

		// Exécutée toutes les 25 ms.
		// Q11 (version intermédiaire, remplacée par Animer en Q12) :
		//     pcarre1->Effacer(this);
		//     pcarre1->Deplacer('s', 1);   // fait descendre le carré
		//     pcarre1->Dessiner(this);
		System::Void timer1_Tick(System::Object ^sender, System::EventArgs ^e)
		{
			// Questions 12/13 : animation avec rebond des deux carrés.
			pcarre1->Animer(this, largeur, hauteur);
			pcarre2->Animer(this, largeur, hauteur);

			// Question 15 : animation du tableau de carrés.
			for (int i = 0; i < tabCarre->Length; i++)
			{
				tabCarre[i]->Animer(this, largeur, hauteur);
			}
		}

		// Question 16 : contrôler la trajectoire de pcarre1 avec les
		// flèches du clavier. L'énoncé parle de l'événement
		// « keypress », mais KeyPress ne reçoit pas les flèches :
		// on utilise KeyDown (avec KeyPreview = true), qui les reçoit.
		// Chaque flèche fixe la direction (dx, dy) du carré rouge ;
		// le rebond de la Q13 continue de s'appliquer aux bords.
		System::Void Form1_KeyDown(System::Object ^sender,
			System::Windows::Forms::KeyEventArgs ^e)
		{
			int pas = 3;
			if (e->KeyCode == Keys::Up)         pcarre1->SetVitesse(0, -pas);
			else if (e->KeyCode == Keys::Down)  pcarre1->SetVitesse(0, pas);
			else if (e->KeyCode == Keys::Left)  pcarre1->SetVitesse(-pas, 0);
			else if (e->KeyCode == Keys::Right) pcarre1->SetVitesse(pas, 0);
		}
	};
}
