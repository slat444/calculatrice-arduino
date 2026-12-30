# 🧮 Calculatrice Arduino UNO R4 WiFi (4 Boutons & Matrice LED)

Une calculatrice autonome réalisée en C++ sur **Arduino UNO R4 WiFi** utilisant uniquement **4 boutons poussoirs** et la **matrice LED intégrée** (12×8) pour l'affichage, sans écran externe ni résistance additionnelle.

---

## ✨ Fonctionnalités
- Saisie de nombres entiers à plusieurs chiffres (ex. `57`, `1024`).
- Support des 4 opérations de base : addition (`+`), soustraction (`-`), multiplication (`*`) et division (`/`) avec gestion de la division par zéro (`ERR`).
- Affichage direct sur la matrice LED intégrée et retour détaillé dans le Moniteur Série (`9600 bauds`).
- Anti-rebond logiciel et utilisation des résistances internes `INPUT_PULLUP`.

---

## 🛠️ Matériel requis
- **1×** Carte Arduino UNO R4 WiFi
- **4×** Boutons poussoirs (4 broches)
- **1×** Breadboard (plaque d'essai)
- **5×** Fils de connexion (jumpers) + petits ponts pour relier les masses

---

## 🔌 Schéma de câblage

Chaque bouton poussoir relie directement une broche analogique (configurée en entrée numérique `INPUT_PULLUP`) à la masse (`GND`) :

| Composant | Broche Arduino | Rôle |
| :--- | :---: | :--- |
| **Bouton 1** | `A2` | Défilement des chiffres (`1`→`9`, `0`) et des opérateurs (`+`, `-`, `*`, `/`) |
| **Bouton 2** | `A3` | Validation d'un chiffre (construction du nombre) |
| **Bouton 3** | `A4` | Validation du 1er nombre, puis validation de l'opérateur |
| **Bouton 4** | `A5` | Calcul et affichage du résultat (`=`) / Réinitialisation |
| **Masse commune** | `GND` | Reliée à la deuxième patte (en diagonale) de chacun des 4 boutons |

> **Astuce de câblage :** Sur un bouton poussoir à 4 pattes, reliez toujours le fil de signal (`A2`–`A5`) et le fil `GND` sur deux pattes **opposées en diagonale** pour garantir le bon fonctionnement du contact.

---

## 🎮 Mode d'emploi des touches

| Bouton | Action | Description |
| :---: | :--- | :--- |
| **`A2`** | **Sélectionner** | • **Saisie d'un nombre :** Fait défiler les chiffres (`1`, `2`, `3` ... `9`, `0`, puis revient à `1`).<br>• **Choix de l'opération :** Fait défiler les signes (`+`, `-`, `*`, `/`). |
| **`A3`** | **Ajouter le chiffre** | Enregistre le chiffre affiché à droite du nombre en cours.<br>*(Ex. : sélectionner `5` → `A3` → sélectionner `7` → `A3` donne `57`)*. |
| **`A4`** | **Étape suivante** | • **1er appui :** Valide le **1er nombre** et passe au choix du signe.<br>• **2e appui :** Valide le **signe** et passe à la saisie du **2e nombre**. |
| **`A5`** | **Égal (`=`) / Reset** | • **1er appui :** Calcule et fait défiler le **résultat** sur la matrice LED.<br>• **2e appui :** Remet la calculatrice à zéro pour un nouveau calcul. |

---

## 💡 Exemple concret : calculer `57 + 8`

1. **Saisir le premier nombre (`57`) :**
   - Appuyer **4 fois** sur `A2` pour afficher `5`, puis appuyer sur `A3`.
   - Appuyer **6 fois** sur `A2` pour afficher `7`, puis appuyer sur `A3`.
2. **Passer à l'opération :**
   - Appuyer sur `A4` (le signe `+` s'affiche par défaut).
3. **Valider l'opération (`+`) :**
   - Appuyer à nouveau sur `A4`.
4. **Saisir le deuxième nombre (`8`) :**
   - Appuyer **7 fois** sur `A2` pour afficher `8`, puis appuyer sur `A3`.
5. **Afficher le résultat :**
   - Appuyer sur `A5` → **`=65`** défile sur la matrice LED.
   - Appuyer encore sur `A5` pour démarrer un nouveau calcul.

---

## 🚀 Installation et téléversement
1. Ouvrir le fichier `.ino` dans l'**Arduino IDE**.
2. Installer le pack de cartes **Arduino UNO R4 Boards** via le *Gestionnaire de cartes*.
3. Sélectionner la carte **Arduino UNO R4 WiFi** et le port série correspondant.
4. Cliquer sur **Téléverser** (`→`).
