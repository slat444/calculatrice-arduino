#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;

// Tes 4 boutons déjà câblés
const int btnPlus  = A2; // Fait défiler (1..9, 0 ou + - * /)
const int btnAjout = A3; // Ajoute le chiffre au nombre (ex: 5 puis 7 -> 57)
const int btnEtape = A4; // Valide le 1er nombre, puis valide l'opération
const int btnEgal  = A5; // Calcule le résultat (et réinitialise si on rappuie)

// Variables de la calculatrice
int etape = 0; // 0 = Nombre 1 | 1 = Opération | 2 = Nombre 2 | 3 = Résultat
long nombre1 = 0;
long nombre2 = 0;
int compteur = 1; // 1 à 10 (10 représente le chiffre 0)
int indexOp = 0;  // 0='+', 1='-', 2='*', 3='/'
char symbolesOp[4] = {'+', '-', '*', '/'};

// Pour éviter que le bouton compte 50 fois en un seul appui
bool etatPrevA2 = HIGH, etatPrevA3 = HIGH, etatPrevA4 = HIGH, etatPrevA5 = HIGH;

void setup() {
  Serial.begin(9600);
  matrix.begin();

  pinMode(btnPlus,  INPUT_PULLUP);
  pinMode(btnAjout, INPUT_PULLUP);
  pinMode(btnEtape, INPUT_PULLUP);
  pinMode(btnEgal,  INPUT_PULLUP);

  afficherSurMatrice("1");
  Serial.println("=== CALCULATRICE PRETE ===");
}

void loop() {
  bool lecA2 = digitalRead(btnPlus);
  bool lecA3 = digitalRead(btnAjout);
  bool lecA4 = digitalRead(btnEtape);
  bool lecA5 = digitalRead(btnEgal);

  // --- BOUTON A2 : Défilement ---
  if (lecA2 == LOW && etatPrevA2 == HIGH) {
    delay(40); // Anti-rebond
    if (etape == 0 || etape == 2) {
      compteur++;
      if (compteur > 10) compteur = 1; // Revient à 1 après 10 (0)
      int chiffreAffiche = (compteur == 10) ? 0 : compteur;
      afficherSurMatrice(String(chiffreAffiche));
      Serial.println("Chiffre : " + String(chiffreAffiche));
    } 
    else if (etape == 1) {
      indexOp = (indexOp + 1) % 4; // Tourne entre +, -, *, /
      afficherSurMatrice(String(symbolesOp[indexOp]));
      Serial.println("Operation : " + String(symbolesOp[indexOp]));
    }
  }

  // --- BOUTON A3 : Enregistre le chiffre dans le nombre ---
  if (lecA3 == LOW && etatPrevA3 == HIGH) {
    delay(40);
    int chiffre = (compteur == 10) ? 0 : compteur;

    if (etape == 0) {
      nombre1 = (nombre1 * 10) + chiffre;
      Serial.println("Nombre 1 actuel = " + String(nombre1));
      compteur = 1; // Remet le sélecteur sur 1
      afficherSurMatrice("1");
    } 
    else if (etape == 2) {
      nombre2 = (nombre2 * 10) + chiffre;
      Serial.println("Nombre 2 actuel = " + String(nombre2));
      compteur = 1;
      afficherSurMatrice("1");
    }
  }

  // --- BOUTON A4 : Passe à l'étape suivante ---
  if (lecA4 == LOW && etatPrevA4 == HIGH) {
    delay(40);
    if (etape == 0) {
      etape = 1; // Passe au choix de l'opération
      indexOp = 0;
      afficherSurMatrice("+");
      Serial.println("Nombre 1 valide (" + String(nombre1) + "). Choisis l'operation.");
    } 
    else if (etape == 1) {
      etape = 2; // Passe à la saisie du 2e nombre
      compteur = 1;
      afficherSurMatrice("1");
      Serial.println("Operation validee (" + String(symbolesOp[indexOp]) + "). Entre le 2e nombre.");
    }
  }

  // --- BOUTON A5 : Calcul du résultat (=) ou Reset ---
  if (lecA5 == LOW && etatPrevA5 == HIGH) {
    delay(40);
    if (etape == 2) {
      etape = 3;
      calculerEtAfficher();
    } 
    else if (etape == 3) {
      // Réinitialise tout pour un nouveau calcul
      nombre1 = 0;
      nombre2 = 0;
      compteur = 1;
      indexOp = 0;
      etape = 0;
      afficherSurMatrice("1");
      Serial.println("\n=== NOUVEAU CALCUL ===");
    }
  }

  etatPrevA2 = lecA2;
  etatPrevA3 = lecA3;
  etatPrevA4 = lecA4;
  etatPrevA5 = lecA5;
}

// Affiche un caractère fixe (1 chiffre ou 1 signe) au centre de la matrice LED
void afficherSurMatrice(String texte) {
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  matrix.textFont(Font_5x7);
  matrix.beginText(4, 1, 0xFFFFFF);
  matrix.println(texte);
  matrix.endText();
  matrix.endDraw();
}

// Calcule l'opération et fait défiler le résultat sur la matrice LED
void calculerEtAfficher() {
  String resultatStr = "";

  if (indexOp == 0) resultatStr = String(nombre1 + nombre2);
  else if (indexOp == 1) resultatStr = String(nombre1 - nombre2);
  else if (indexOp == 2) resultatStr = String(nombre1 * nombre2);
  else if (indexOp == 3) {
    if (nombre2 == 0) resultatStr = "ERR";
    else resultatStr = String((float)nombre1 / (float)nombre2, 2); // 2 décimales
  }

  String equation = String(nombre1) + " " + String(symbolesOp[indexOp]) + " " + String(nombre2) + " = " + resultatStr;
  Serial.println("RESULTAT : " + equation);

  // Défilement du résultat sur les LED de l'Arduino
  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  matrix.textScrollSpeed(70);
  matrix.textFont(Font_5x7);
  matrix.beginText(0, 1, 0xFFFFFF);
  matrix.println("  =" + resultatStr + "  ");
  matrix.endText(SCROLL_LEFT);
  matrix.endDraw();
}
