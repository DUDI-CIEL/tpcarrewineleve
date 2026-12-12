#pragma once
// TP9 POO carrés animés — Amaury Dudillieu Tison (BTS CIEL 1ère année)
// Partie graphique .NET (C++/CLI, Windows Forms), questions 9 à 16.
//
// RECONSTRUCTION : le projet squelette « tpcarrewineleve » fourni par
// l'enseignant n'était pas présent dans l'archive reçue (seul le PDF du
// sujet s'y trouvait). Cette classe reprend donc les méthodes testées en
// mode console (Q1 à Q8) et ajoute ce que demandent les Q11 à Q16 :
// dessin/effacement, attributs dx/dy, méthode Animer avec rebond sur les
// bords, et une couleur par carré. Les signatures Effacer/Dessiner du
// squelette d'origine n'étant pas connues, elles sont définies ici de
// façon cohérente avec l'énoncé (handle de la fenêtre en paramètre).
// Code NON compilé ni testé (pas d'environnement Windows/.NET disponible).

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace tpcarrewineleve {

	/// <summary>
	/// Un carré défini par les coordonnées (sx, sy) de son sommet
	/// supérieur gauche, son côté « cote » (en pixels), sa vitesse
	/// (dx, dy) en pixels par pas d'animation et sa couleur.
	/// </summary>
	public ref class CCarre
	{
	private:
		int sx;		// abscisse du sommet supérieur gauche (pixels)
		int sy;		// ordonnée du sommet supérieur gauche (pixels)
		int cote;	// longueur du côté (pixels)
		int dx;		// déplacement horizontal par pas d'animation (Q12)
		int dy;		// déplacement vertical par pas d'animation (Q12)
		Color couleur;	// couleur de remplissage (Q14/Q15)

	public:
		// Question 7 (console) + Q12 : constructeur par défaut.
		// dx et dy sont initialisés à 1 comme demandé en Q12.
		CCarre(void)
		{
			sx = 0;
			sy = 0;
			cote = 50;
			dx = 1;
			dy = 1;
			couleur = Color::Red;
		}

		// Question 7 (console) : constructeur paramétré.
		CCarre(int sx1, int sy1, int cote1)
		{
			sx = sx1;
			sy = sy1;
			cote = cote1;
			dx = 1;
			dy = 1;
			couleur = Color::Red;
		}

		// ---- Question 2 (console) / Question 9 : setters ----
		/// <summary>Affecte sx1 à sx. Entrée : sx1 (pixels). Sortie : aucune.</summary>
		void Setsx(int sx1) { sx = sx1; }
		/// <summary>Affecte sy1 à sy. Entrée : sy1 (pixels). Sortie : aucune.</summary>
		void Setsy(int sy1) { sy = sy1; }
		/// <summary>Affecte cote1 à cote. Entrée : cote1 (pixels). Sortie : aucune.</summary>
		void Setcote(int cote1) { cote = cote1; }
		// L'énoncé Q10 écrit « SetCote » : alias pour rester compatible
		// avec les deux orthographes du sujet.
		void SetCote(int cote1) { cote = cote1; }
		/// <summary>Fixe la couleur du carré (Q14). Entrée : couleur .NET.</summary>
		void SetCouleur(Color couleur1) { couleur = couleur1; }
		/// <summary>Fixe la vitesse (dx, dy) en pixels par pas (Q12/Q15/Q16).</summary>
		void SetVitesse(int dx1, int dy1) { dx = dx1; dy = dy1; }

		// ---- Question 3 (console) / Question 9 : getters ----
		/// <summary>Retourne sx.</summary>
		int Getsx(void) { return sx; }
		/// <summary>Retourne sy.</summary>
		int Getsy(void) { return sy; }
		/// <summary>Retourne cote.</summary>
		int GetCote(void) { return cote; }
		int Getdx(void) { return dx; }
		int Getdy(void) { return dy; }

		// ---- Question 4 (console) / Question 9 ----
		/// <summary>
		/// « Déplace » le carré sans le dessiner : modifie sx/sy en
		/// ajoutant ou retranchant « saut » selon la direction.
		/// Entrées : direction ('n' nord, 's' sud, 'o' ouest, 'e' est),
		/// saut (pixels). Sortie : aucune.
		/// </summary>
		void Deplacer(char direction, int saut)
		{
			if (direction == 'n') sy -= saut;		// nord : vers le haut
			else if (direction == 's') sy += saut;	// sud : vers le bas
			else if (direction == 'o') sx -= saut;	// ouest : vers la gauche
			else if (direction == 'e') sx += saut;	// est : vers la droite
			// direction inconnue : aucun déplacement
		}

		// ---- Question 5 (console) / Question 9 : surcharge par vecteur ----
		/// <summary>
		/// Déplace le carré du vecteur (dx1, dy1), ajouté aux coordonnées
		/// du sommet. Entrées : dx1, dy1 (pixels). Sortie : aucune.
		/// </summary>
		void Deplacer(int dx1, int dy1)
		{
			sx += dx1;
			sy += dy1;
		}

		// ---- Dessin (utilisé dès la Q11) ----
		/// <summary>
		/// Dessine le carré plein, dans sa couleur, sur la fenêtre.
		/// Entrée : handle de la fenêtre (form). Sortie : aucune.
		/// </summary>
		void Dessiner(Form ^form)
		{
			Graphics ^g = form->CreateGraphics();
			SolidBrush ^pinceau = gcnew SolidBrush(couleur);
			g->FillRectangle(pinceau, sx, sy, cote, cote);
			delete pinceau;
			delete g;
		}

		/// <summary>
		/// Efface le carré en redessinant un rectangle de la couleur de
		/// fond de la fenêtre à son emplacement actuel.
		/// Entrée : handle de la fenêtre (form). Sortie : aucune.
		/// </summary>
		void Effacer(Form ^form)
		{
			Graphics ^g = form->CreateGraphics();
			SolidBrush ^pinceau = gcnew SolidBrush(form->BackColor);
			// +1 pixel de marge pour ne pas laisser de trace de bord
			g->FillRectangle(pinceau, sx, sy, cote + 1, cote + 1);
			delete pinceau;
			delete g;
		}

		// ---- Questions 12 et 13 : animation avec rebond ----
		/// <summary>
		/// Anime le carré d'un pas : l'efface, le déplace de (dx, dy),
		/// le redessine. Si le carré atteint un bord de la zone client,
		/// dx et/ou dy sont inversés pour le faire rebondir (Q13), et la
		/// position est ramenée dans la fenêtre (utile après un
		/// redimensionnement de la fenêtre à la souris).
		/// Entrées : form (handle de la fenêtre), largeur et hauteur de
		/// la zone client (pixels). Sortie : aucune.
		/// </summary>
		void Animer(Form ^form, int largeur, int hauteur)
		{
			Effacer(form);

			sx += dx;
			sy += dy;

			// Rebond horizontal (Q13)
			if (sx <= 0) { sx = 0; dx = -dx; }
			if (sx + cote >= largeur) { sx = largeur - cote; dx = -dx; }
			// Rebond vertical (Q13)
			if (sy <= 0) { sy = 0; dy = -dy; }
			if (sy + cote >= hauteur) { sy = hauteur - cote; dy = -dy; }
			// Fenêtre devenue plus petite que le carré : on reste à 0
			if (sx < 0) sx = 0;
			if (sy < 0) sy = 0;

			Dessiner(form);
		}
	};
}
