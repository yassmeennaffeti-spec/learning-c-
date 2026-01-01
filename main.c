#include<ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include<windows.h>
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define MAX_LIVRES 100
#define MAX_TAILLE_TITRE 100
#define MAX_EMPRUNTS 30
#define MAX_CIN 20
//tableaux pour les emprunts
char T_CIN[MAX_EMPRUNTS][MAX_CIN];
int T_NLivre_emprunt[MAX_EMPRUNTS];
int T_Jour_emp[MAX_EMPRUNTS];
int T_Mois_emp[MAX_EMPRUNTS];
int T_Annee_emp[MAX_EMPRUNTS];
int T_Jour_ret[MAX_EMPRUNTS];
int T_Mois_ret[MAX_EMPRUNTS];
int T_Annee_ret[MAX_EMPRUNTS];
int T_Retourne[MAX_EMPRUNTS];
int nombre_emprunts = 0;
//tableaux pour les livres
int T_NLivre[MAX_LIVRES];
char T_Titre[MAX_LIVRES][MAX_TAILLE_TITRE];
int T_Nbr_exp[MAX_LIVRES];
int nombre_livres = 0;
// Fonctions utilitaires pour les dates
int estBissextile(int annee);
int joursDansMois(int mois, int annee);
int joursDepuis1900(int j, int m, int a);
int joursEntreDates(int j1, int m1, int a1, int j2, int m2, int a2);
int DateValide(int jour, int mois, int annee);
//déclaration des fonction pour les emprunts
void ajouterEmprunt();
void consulterEmpruntsAdherent();
void enregistrerRetourLivre();
void afficherEmpruntsEnCours();
void afficherLivresEnRetard();
void afficherEmpruntsParDateRetour();
void supprimerEmpruntsParPeriode();
void initialiserEmprunts();
int compterEmpruntsAdherent(char cin[]);
int trouverLivreDisponible(int numero_livre);
void afficherEmprunt(int ind);
// declaration des fonction de la partie 3
void compterlivreadherentemprunts();
void afficherlivreplusempruntes();
void afficherlivrejamaisemprunte();
void afficherlivreplusemprunte_periode();
void afficher_emprunteurs_plus_frequents();
//déclaration des fonctions pour les livres
void initialiserBibliotheque();
void afficherMenuPrincipal();
void afficherMenuGestion();
void afficherTousLesLivres();
void ajouterNouveauLivre();
void supprimerLivre();
void afficherMenuEmprunts();
void modifierNombreExemplaires();
void rechercherLivre();
void afficherLivresDisponibles();
int controlerSaisieEntier(char message[], int min, int max);
void controlerSaisieChaine(char message[], char chaine[], int taille_max);
int rechercherLivreParNumero(int numero);
int rechercherLivreParTitre(char titre[]);
void viderBuffer();
void afficherLivre(int index);
void affichermenustatistiques();

int main() {
    initialiserBibliotheque();
    initialiserEmprunts();
    afficherMenuPrincipal();
    return 0;
    }
int controlerSaisieEntier(char message[], int min, int max) {
    char chaine[50];
    int i, saisie_valide = 0, valeur;
    while (saisie_valide == 0) {

        printf("%s", message);
        scanf("%s", chaine);
        saisie_valide = 1;
        i = 0;
        while (i < strlen(chaine) && saisie_valide == 1) {
            if (!isdigit(chaine[i])) {
                saisie_valide = 0;
            }
            i++;
}
        if (saisie_valide == 1) {
            valeur = atoi(chaine);
            if (valeur < min || valeur > max) {
                    Beep(300,200);
                printf("\033[31m Erreur : entre %d et %d.\033[0m \n", min, max);
                saisie_valide = 0;
            }

        } else {
         Beep(300,200);
            printf(" \033[31m Erreur : chiffres uniquement.\033[0m \n");}}
    return valeur;}
void controlerSaisieChaine(char message[], char chaine[], int taille_max) {
    int valide = 0;
    while (!valide) {
        printf("%s", message);
        scanf(" ");
        fgets(chaine, taille_max, stdin);

        int len = strlen(chaine);

        if (len > 0 && chaine[len - 1] == '\n') {
            chaine[len - 1] = '\0';
            len--;}
        if (len > 0)
            valide = 1;
        else
           {Beep(200,300);
            printf("\033[31m Erreur : La saisie ne peut pas être vide.\033[0m\n");}
    }}
void initialiserBibliotheque() {
    char noms_livres[15][100] = {
"The lord of the rings",
        "The hobbit",
        "The odyssey",
        "The alchemist",
        "Harry potter",
        "The name of the wind",
        "1984",
        "Les miserables",
        "Crime and punishment",
        "Gone girl",
        "Dune",
        "The witcher",
        "Snow crash",
        "Hyperion",
        "Dracula"};
    int numeros_livres[15] = {
        1, 2, 3, 4, 5,
        6, 7, 8, 9, 10,
        11, 12, 13, 14, 15};
    int exemplaires_livres[15] = {
        8, 5, 12, 15, 6,
        9, 7, 4, 11, 8,
        6, 5, 10, 7, 9};
    int i = 0;
    while (i < 15) {
        T_NLivre[i] = numeros_livres[i];
        strcpy(T_Titre[i], noms_livres[i]);
        T_Nbr_exp[i] = exemplaires_livres[i];
        i++;
    }

    nombre_livres = 15;
}
void afficherLivre(int ind) {
    printf("\033[33m| %-8d | %-35s | %-15d |\033[0m\n",
           T_NLivre[ind], T_Titre[ind], T_Nbr_exp[ind]);
}
void afficherTousLesLivres() {
    printf("\n\033[36m === LISTE DE TOUS LES LIVRES ===\033[0m \n");
    printf("+----------+-----------------------+--------------+-----------------+\n");
    printf("| Numero   | Titre                               | Exemplaires     |\n");
    printf("+----------+-------------------------------------+-----------------+\n");
    if (nombre_livres == 0) {
            Beep(200,300);
        printf("\033[31m | %-65s |\n", "Aucun livre dans la bibliotheque\033[0m");
        printf("+-------------------------------------------------------------------+\n");
    } else {
        int i;
        for (i = 0; i < nombre_livres; i++) {
            afficherLivre(i);}
        printf("+----------+-------------------------------------+------------------+\n");
        printf("\033[36m Total des livres : %d\033[0m \n", nombre_livres);
    }}
int rechercherLivreParNumero(int numero) {
    int i = 0;
    int trouve = -1;
    while (i < nombre_livres && trouve == -1) {
        if (T_NLivre[i] == numero) {
            trouve = i;}
        i++;}
    return trouve;}
int rechercherLivreParTitre(char titre[]) {
    int i = 0;
    int trouve = -1;
    while (i < nombre_livres && trouve == -1) {
        if (strcmp(T_Titre[i], titre) == 0) {
            trouve = i;}
        i++;}
    return trouve;}
void ajouterNouveauLivre() {
    printf("\033[1;35m === AJOUT D'UN NOUVEAU LIVRE ===\033[0m \n");
    if (nombre_livres >= MAX_LIVRES) {
            Beep(300,200);
        printf("\033[31m Erreur : La bibliotheque est pleine. Impossible d'ajouter un nouveau livre.\033[0m\n");
        return;}
    int nouveau_numero;
    char nouveau_titre[MAX_TAILLE_TITRE];
    int nombre_exemplaires;
      controlerSaisieChaine("\033[34m Entrez le titre du livre :\033[0m ", nouveau_titre, MAX_TAILLE_TITRE);
          int existe = rechercherLivreParTitre(nouveau_titre);
                if (existe != -1) {
                    Beep(300,200);
                  printf("\033[31m Ce livre existe deja dans la bibliotheque.\033[0m\n");
                  printf("\033[33m Livre actuel : \033[0m");
                  afficherLivre(existe);
                  int ajout_exemplaires = controlerSaisieEntier("\033[34m Combien d'exemplaires souhaitez-vous ajouter ?\033[0m ", 1, 1000);
                  T_Nbr_exp[existe] += ajout_exemplaires;
                  Beep(1500,150);
                   printf("\033[32m Nombre d'exemplaires mis a jour avec succes !\033[0m \n");
        printf("\033[33m Nouvel etat du livre :\033[0m \n");
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
        printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
        afficherLivre(existe);
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
        return;}
                else
      {int numero_valide = 0;
    while (!numero_valide) {
        nouveau_numero = controlerSaisieEntier("\033[34m Entrez le numero du livre : \033[0m", 1, 9999);
        if (rechercherLivreParNumero(nouveau_numero) == -1) {
            numero_valide = 1;
        } else {
            Beep(300,200);
            printf(" \033[31m Un livre avec ce numero existe deja.\033[0m\n");}}
    nombre_exemplaires = controlerSaisieEntier("\033[34m Entrez le nombre d'exemplaires :\033[0m ", 1, 1000);

    T_NLivre[nombre_livres] = nouveau_numero;
    strcpy(T_Titre[nombre_livres], nouveau_titre);
    T_Nbr_exp[nombre_livres] = nombre_exemplaires;
    nombre_livres++;
Beep(1500,150);
    printf("\n\033[32m Livre ajoute avec succes !\033[0m \n");
    printf("\033[33m Details du livre ajoute :\033[0m  \n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    afficherLivre(nombre_livres - 1);
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
}}
void supprimerLivre() {
    printf("\033[1;35m === SUPPRESSION D'UN LIVRE ===\033[0m \n");

    if (nombre_livres == 0) {
            Beep(300,200);
        printf("\033[31m La bibliotheque est vide. Aucun livre a supprimer.\033[0m\n");
        return;
    }
    int choix;
    printf("\033[34m Choisissez le mode de recherche :\n\033[0m");
    printf("1. Par numero\n");
    printf("2. Par titre\n");
    choix = controlerSaisieEntier("\033[34m Votre choix (1-2) :\033[0m", 1, 2);

    int index = -1;

    if (choix == 1) {
        int numero = controlerSaisieEntier("\033[34m Entrez le numero du livre a supprimer : \033[0m", 1, 9999);
        index = rechercherLivreParNumero(numero);
    } else {
        char titre[MAX_TAILLE_TITRE];
        controlerSaisieChaine("\033[34m Entrez le titre du livre a supprimer :\033[0m ", titre, MAX_TAILLE_TITRE);
        index = rechercherLivreParTitre(titre);
    }
    if (index == -1) {
            Beep(300,200);
        printf("\033[31m Livre non trouve.\033[0m\n");
        return;}
    printf("\033[33m \nLivre trouve :\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    afficherLivre(index);
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    int confirmation = controlerSaisieEntier("\033[34m Confirmez la suppression (1=Oui, 0=Non) :\033[0m ", 0, 1);

    if (confirmation == 1) {
        int i = index;
        while (i < nombre_livres - 1) {
            T_NLivre[i] = T_NLivre[i + 1];
            strcpy(T_Titre[i], T_Titre[i + 1]);
            T_Nbr_exp[i] = T_Nbr_exp[i + 1];
            i++;}
        nombre_livres--;
        Beep(1500,150);
        printf("\033[32m Livre supprime avec succes !\033[0m\n");
    } else {
        Beep(300,200);
        printf("\033[31m Suppression annulee.\033[0m \n");}}
void modifierNombreExemplaires() {
    printf("\033[1;35m \n=== MODIFICATION DU NOMBRE D'EXEMPLAIRES ===\033[0m\n");

    if (nombre_livres == 0) {
            Beep(300,200);
        printf("\033[31m La bibliotheque est vide.\033[0m\n");
        return;}
    int choix;
    printf("\033[34m Choisissez le mode de recherche :\033[0m\n");
    printf("1. Par numero\n");
    printf("2. Par titre\n");
    choix = controlerSaisieEntier("\033[34m Votre choix (1-2) :\033[0m ", 1, 2);
    int index = -1;
    if (choix == 1) {
        int numero = controlerSaisieEntier("\033[34m Entrez le numero du livre : \033[0m", 1, 9999);
        index = rechercherLivreParNumero(numero);
    } else {
        char titre[MAX_TAILLE_TITRE];
        controlerSaisieChaine("\033[34m Entrez le titre du livre : \033[0m", titre, MAX_TAILLE_TITRE);
        index = rechercherLivreParTitre(titre);
    }

    if (index == -1) {
            Beep(300,200);
        printf("\033[31m Livre non trouve.\033[0m\n");
        return;}
    printf("\n\033[33m Livre actuel :\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    afficherLivre(index);
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    int nouveaux_exemplaires = controlerSaisieEntier("\033[34m Entrez le nouveau nombre d'exemplaires :\033[0m ", 0, 1000);

    T_Nbr_exp[index] = nouveaux_exemplaires;
Beep(1500,150);
    printf("\033[32m Nombre d'exemplaires modifie avec succes !\033[0m\n");
    printf("\033[33mNouvel etat du livre :\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
    afficherLivre(index);
    printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
}
void rechercherLivre() {
    printf("\n\033[1;35m=== RECHERCHE D'UN LIVRE ===\033[0m\n");

    if (nombre_livres == 0) {
        printf("\033[31m La bibliotheque est vide.\033[0m\n");
        return;}
    int choix;
    printf("\033[34m Choisissez le mode de recherche :\033[0m\n");
    printf("1. Par numero\n");
    printf("2. Par titre\n");
    choix = controlerSaisieEntier("\033[34m Votre choix (1-2) : \033[0m", 1, 2);
        int index = -1;
    if (choix == 1) {
        int numero = controlerSaisieEntier("\033[34mEntrez le numero du livre :\033[0m ", 1, 9999);
        index = rechercherLivreParNumero(numero);
    } else {
        char titre[MAX_TAILLE_TITRE];
        controlerSaisieChaine("\033[34m Entrez le titre du livre :\033[0m ", titre, MAX_TAILLE_TITRE);
        index = rechercherLivreParTitre(titre);}
    if (index == -1) {
            Beep(300,200);
        printf("\033[31m Livre non trouve.\033[0m\n");
    } else {
        Beep(1500,150);
        printf("\n\033[33m Livre trouve :\033[0m\n");
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
        printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
        afficherLivre(index);
        printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");}
}
void afficherLivresDisponibles() {
printf("\n\033[1;35m=== LIVRES DISPONIBLES A L'EMPRUNT ===\033[0m\n");
printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
printf("\033[33m| Numero   | Titre                               | Exemplaires     |\033[0m\n");
printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
int livres_disponibles = 0;
for (int i = 0; i < nombre_livres; i++) {

    int dispo = T_Nbr_exp[i];
    for (int k = 0; k < nombre_emprunts; k++) {
        if (T_NLivre_emprunt[k] == T_NLivre[i] && T_Retourne[k] == 0) {
            dispo--;   // diminution juste dans l'affichage
        }
    }
    if (dispo > 0) {
        printf("\033[33m| %-8d | %-35s | %-15d |\033[0m\n",
               T_NLivre[i], T_Titre[i], dispo);
        livres_disponibles++;
    }
}
printf("\033[33m+----------+-------------------------------------+-----------------+\033[0m\n");
if (livres_disponibles == 0) {
    Beep(300,200);
    printf("\033[31m Aucun livre disponible pour l'emprunt.\033[0m\n");
} else {
    printf("\033[33m Total des livres disponibles : %d\033[0m\n", livres_disponibles);
}
}
void afficherMenuGestion() {
        int choix;
    do {
            system("cls");
        printf(  "\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||---------------------------            GESTION DE LA BIBLIOTHEQUE              -------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||                                1. AFFICHER TOUS LES LIVRES DE LA BIBLIOTHEQUE                                            ||\033[0m\n");
        printf("\n\033[1;35m||                                2. AJOUTER UN NOUVEAU LIVRE                                                               ||\033[0m\n");
        printf("\n\033[1;35m||                                3. SUPPRIMER UN LIVRE                                                                     ||\033[0m\n");
        printf("\n\033[1;35m||                                4. MODIFIER LE NOMBRE D'EXEMPLAIRES D'UN LIVRE                                            ||\033[0m\n");
        printf("\n\033[1;35m||                                5. RECHERCHER UN LIVRE                                                                    ||\033[0m\n");
        printf("\n\033[1;35m||                                6. AFFICHER LES LIVRES DISPONIBLES                                                        ||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[1;35m||                                7. MENU PRINCIPAL                                                                         ||\033[0m\n");
        printf("\n\033[1;35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        choix = controlerSaisieEntier("\033[34m Veuillez choisir une option (1-7):\033[0m ", 1, 7);
        switch(choix) {
            case 1:
                 system("cls");
                afficherTousLesLivres();
                system("pause");
                break;
            case 2:
                system("cls");
                ajouterNouveauLivre();
                 system("pause");
                break;
            case 3:
                system("cls");
                supprimerLivre();
                system("pause");
                break;
            case 4:
                system("cls");
                modifierNombreExemplaires();
                system("pause");
                break;
            case 5:
                system("cls");
                rechercherLivre();
                system("pause");
                break;
            case 6:
                system("cls");
                afficherLivresDisponibles();
                system("pause");
                break;
            case 7:
                system("cls");
                printf("Retour au menu principal...\n");
                break;
                system("cls");
        }
    } while (choix != 7);
}
// ==================== PARTIE 2 - GESTION DES EMPRUNTS ====================
int estBissextile(int annee) {
    if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0))
        return 1;
    return 0;
}
int joursDansMois(int mois, int annee) {
    int jours = 31;
    if (mois == 4 || mois == 6 || mois == 9 || mois == 11)
        jours = 30;
    else if (mois == 2) {
        if (estBissextile(annee) == 1)
            jours = 29;
        else
            jours = 28;
    }
    return jours;}
int DateValide(int jour, int mois, int annee)
{
    int valide = 1;
    if (annee < 1900)
        valide = 0;
    if (mois < 1 || mois > 12)
        valide = 0;
    int maxj = joursDansMois(mois, annee);
    if (jour < 1 || jour > maxj)
        valide = 0;
    return valide;
}
int saisirAnnee() {
    int an = controlerSaisieEntier("\033[34m Entrer l'annee : \033[0m", 1900, 2030);
    return an;
}
int saisirMois() {
    int mo = controlerSaisieEntier("\033[34m Entrer le mois (1-12) :\033[0m ", 1, 12);
    return mo;
}
int saisirJour(int mois, int annee) {
    int max = joursDansMois(mois, annee);
    int j = controlerSaisieEntier("\033[34m Entrer le jour :\033[0m ", 1, max);
    return j;
}
void saisirDateTAB(int date[3])
 {
    int a = saisirAnnee();
    int m = saisirMois();
    int j = saisirJour(m, a);
    date[0] = j;
    date[1] = m;
    date[2] = a;
}
int joursDepuis1900(int j, int m, int a) {
    int jours = (a - 1900) * 365 + (a - 1900) / 4 - (a - 1900) / 100 + (a - 1900) / 400;
    int joursMois[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    jours += joursMois[m - 1] + j;
    if (m > 2 && estBissextile(a)) jours++;
    return jours;
}
int joursEntreDates(int j1, int m1, int a1, int j2, int m2, int a2) {
    return joursDepuis1900(j2, m2, a2) - joursDepuis1900(j1, m1, a1);
}
void saisirCINDans(char tabc[]) {
    int valide = 0;
    while (valide == 0) {
        controlerSaisieChaine("\033[34m Entrer CIN (exactement 8 chiffres) :\033[0m ", tabc, MAX_CIN);
        int len = strlen(tabc);
        if (len != 8) {
                Beep(300,200);
            printf("\033[31m Erreur : CIN doit contenir exactement 8 chiffres.\033[0m\n");
        } else {
            int i = 0;
            int tousChiffres = 1;
            while (i < 8) {
                if (tabc[i] < '0' || tabc[i] > '9') tousChiffres = 0;
                i++;
            }
            if (tousChiffres == 1)
                valide = 1;
            else
            {
                Beep(300,200);
                printf("\033[31m Erreur : CIN doit contenir uniquement des chiffres.\033[0m\n");}
        }}}
int compterEmpruntsAdherent(char cin[]) {
    int i = 0;
    int compteur = 0;
    while (i < nombre_emprunts) {
        if (strcmp(T_CIN[i], cin) == 0 && T_Retourne[i] == 0)
            compteur++;
        i++;}
    return compteur;
}
int compterEmpruntsLivre(int numLivre) {
    int i = 0;
    int compteur = 0;
    while (i < nombre_emprunts) {
        if (T_NLivre_emprunt[i] == numLivre && T_Retourne[i] == 0)
            compteur++;
        i++;
    }
    return compteur;
}
int trouverIndexRetourLePlusProche(int numLivre) {
    int i = 0;
    int minIndex = -1;
    while (i < nombre_emprunts) {
        if (T_NLivre_emprunt[i] == numLivre && T_Retourne[i] == 0) {
            if (minIndex == -1) {
                minIndex = i;
            } else {
                if (T_Annee_ret[i] < T_Annee_ret[minIndex] ||
                    (T_Annee_ret[i] == T_Annee_ret[minIndex] && T_Mois_ret[i] < T_Mois_ret[minIndex]) ||
                    (T_Annee_ret[i] == T_Annee_ret[minIndex] && T_Mois_ret[i] == T_Mois_ret[minIndex] && T_Jour_ret[i] < T_Jour_ret[minIndex])) {
                    minIndex = i;
                }}}
        i++;
    }
    return minIndex;
}
void afficherEmprunt(int index) {
    printf("\033[33m CIN %s | Livre %d | Emprunt: %02d/%02d/%04d | Retour prevu: %02d/%02d/%04d | %s\033[34m\n",
           T_CIN[index],
           T_NLivre_emprunt[index],
           T_Jour_emp[index], T_Mois_emp[index], T_Annee_emp[index],
           T_Jour_ret[index], T_Mois_ret[index], T_Annee_ret[index],
           (T_Retourne[index] ? "\033[33m RETOURNE\033[34m" : "\033[33m EN COURS\033[34m"));
}
/* ================== FONCTIONS PRINCIPALES DE LA PARTIE 2 ================== */
void ajouterEmprunt() {
        afficherLivresDisponibles();
    printf("\n\033[1;35m === AJOUT D'UN EMPRUNT ===\033[0m\n");

    char cinemp[MAX_CIN];
    saisirCINDans(cinemp);

    if (compterEmpruntsAdherent(cinemp) >= 7) {
            Beep(300,200);
        printf("\033[31m Erreur : cet adherent a deja 7 emprunts en cours.\033[0m\n");
        return;
    }
    int numLivre = controlerSaisieEntier("\033[34m Entrer le numero du livre :\033[0m ", 1, 9999);
    int indexLivre = rechercherLivreParNumero(numLivre);
    if (indexLivre == -1) {
        Beep(300,200);
        printf("\033[31m Livre introuvable.\033[0m\n");
        return;
    }
    if (T_Nbr_exp[indexLivre] == 0) {
        int ind = trouverIndexRetourLePlusProche(numLivre);
        if (ind == -1) {
            Beep(300,200);
            printf("\033[31m Aucun exemplaire et aucune date de retour connue.\033[0m\n");
        } else {
            Beep(300,200);
            printf("\033[31m Aucun exemplaire disponible. Retour le plus proche : %02d/%02d/%04d \033[0m\n",
                   T_Jour_ret[ind], T_Mois_ret[ind], T_Annee_ret[ind]);
        }
        return;
    }
    int dateEmprunt[3];
    int dateRetour[3];

    printf("\033[34m Saisir la date d'emprunt :\033[0m\n");
    saisirDateTAB(dateEmprunt);

    printf("\033[34m Saisir la date de retour prevue :\033[0m\n");
    saisirDateTAB(dateRetour);

    int j1 = dateEmprunt[0], m1 = dateEmprunt[1], a1 = dateEmprunt[2];
    int j2 = dateRetour[0], m2 = dateRetour[1], a2 = dateRetour[2];

        int difference = joursEntreDates(j1, m1, a1, j2, m2, a2);
    if (difference < 0 || difference > 31) {
            Beep(300,200);
        printf("\033[31m Erreur : la date de retour doit etre superieure ou egale a la date d'emprunt et la difference ne doit pas depasser un mois.\033[0m\n");
        return;
        }
    int i = nombre_emprunts;
    strcpy(T_CIN[i], cinemp);
    T_NLivre_emprunt[i] = numLivre;
    T_Jour_emp[i] = j1; T_Mois_emp[i] = m1; T_Annee_emp[i] = a1;
    T_Jour_ret[i] = j2; T_Mois_ret[i] = m2; T_Annee_ret[i] = a2;
    T_Retourne[i] = 0;

    nombre_emprunts++;
Beep(1500,150);
    printf("\033[32m Emprunt ajoute avec succes !\033[0m\n");
}
void consulterEmpruntsAdherent() {
    printf("\n\033[1;35m=== CONSULTER EMPRUNTS D'UN ADHERENT ===\033[0m\n");
    char cinLoc[MAX_CIN];
    saisirCINDans(cinLoc);
    int i = 0;
    int trouve = 0;
    while (i < nombre_emprunts) {
        if (strcmp(T_CIN[i], cinLoc) == 0) {
            afficherEmprunt(i);
            trouve = 1;
        }
        i++;
    }
    if (!trouve)
      {Beep(300,200);
        printf("\033[31m Aucun emprunt pour ce CIN.\033[0m\n");}}
void enregistrerRetourLivre() {
    printf("\n\033[1;35m=== ENREGISTRER RETOUR D'UN LIVRE ===\033[0m\n");
    char cinemp[MAX_CIN];
    saisirCINDans(cinemp);
    int numLivre = controlerSaisieEntier("\033[34m Entrez le numero du livre rendu :\033[0m ", 1, 9999);
    int i = 0;
    int trouve = -1;
    while (i < nombre_emprunts && trouve == -1) {
        if (strcmp(T_CIN[i], cinemp) == 0 && T_NLivre_emprunt[i] == numLivre && T_Retourne[i] == 0) {
            trouve = i;
        }
        i++;
    }
    if (trouve == -1) {
            Beep(300,200);
        printf("\033[31m Aucun emprunt en cours correspond a ce CIN et ce livre.\033[0m\n");
        return;
    }
    T_Retourne[trouve] = 1;
    int livreRe = rechercherLivreParNumero(numLivre);
    if (livreRe != -1) {
        T_Nbr_exp[livreRe]++;
    }Beep(1500,150);
    printf("\033[32m Retour enregistre avec succes.\033[0m\n");
}
void afficherEmpruntsEnCours() {
    printf("\033[1;35m \n=== EMPRUNTS EN COURS ===\033[0m\n");
    int i = 0;
    int found = 0;
    while (i < nombre_emprunts) {
        if (T_Retourne[i] == 0) {
            afficherEmprunt(i);
            found = 1;
        }
        i++;
    }Beep(300,200);
        if (!found) printf("\033[31m Aucun emprunt en cours.\033[0m\n");
}
void afficherLivresEnRetard() {
    printf("\n\033[1;35m=== AFFICHER LIVRES EN RETARD ===\033[0m\n");
    int dateRef[3];

    printf("\033[34m Saisir la date de reference (aujourd'hui) :\033[0m\n");
    saisirDateTAB(dateRef);
    int jRef = dateRef[0], mRef = dateRef[1], aRef = dateRef[2];

    printf("\033[36m Date de reference : %02d/%02d/%04d\033[0m\n", jRef, mRef, aRef);

    int i = 0;
    int found = 0;
    while (i < nombre_emprunts) {
        if (T_Retourne[i] == 0) {
            int retard = 0;
            if (T_Annee_ret[i] < aRef) retard = 1;
            else if (T_Annee_ret[i] == aRef) {
                if (T_Mois_ret[i] < mRef) retard = 1;
                else if (T_Mois_ret[i] == mRef) {
                    if (T_Jour_ret[i] < jRef) retard = 1;
                }
            }
            if (retard == 1) {
                afficherEmprunt(i);
                found = 1;
            }
        }
        i++;
    }Beep(300,200);
    if (!found) printf("\033[31m Aucun livre en retard.\033[0m\n");
}
void afficherEmpruntsParDateRetour() {
    printf("\n\033[1;35m=== AFFICHER EMPRUNTS PAR DATE DE RETOUR ===\033[0m\n");
    int dateRet[3];
    saisirDateTAB(dateRet);
    int j = dateRet[0], m = dateRet[1], a = dateRet[2];
    int i = 0;
    int found = 0;
    while (i < nombre_emprunts) {
        if (T_Jour_ret[i] == j && T_Mois_ret[i] == m && T_Annee_ret[i] == a) {
            afficherEmprunt(i);
            found = 1;
        }
        i++;
    }Beep(300,200);
    if (!found) printf("\033[31m Aucun emprunt avec cette date de retour.\033[0m\n");
}
void supprimerEmpruntsParPeriode() {
    printf("\n\033[1;35m=== SUPPRIMER EMPRUNTS PAR PERIODE ===\033[0m\n");
    int d1[3], d2[3];
    printf("\033[36m Date debut :\033[0m\n");
    saisirDateTAB(d1);
    printf("\033[36m Date fin :\033[0m\n");
    saisirDateTAB(d2);
    int periodeValide = 1;
if (d1[2] > d2[2]) periodeValide = 0;
else if (d1[2] == d2[2]) {
    if (d1[1] > d2[1]) periodeValide = 0;
    else if (d1[1] == d2[1]) {
        if (d1[0] > d2[0]) periodeValide = 0;
    }
}
if (!periodeValide) {
    printf("\033[31mErreur : La date de debut ne peut pas etre superieure a la date de fin.\033[0m\n");
    Beep(300,200);
    return;
}
    int i = 0;
    int k = 0;
    while (i < nombre_emprunts) {
        int apresDebut = 0;
        if (T_Annee_emp[i] > d1[2]) apresDebut = 1;
        else if (T_Annee_emp[i] == d1[2]) {
            if (T_Mois_emp[i] > d1[1]) apresDebut = 1;
            else if (T_Mois_emp[i] == d1[1]) {
                if (T_Jour_emp[i] >= d1[0]) apresDebut = 1;
            }}
        int avantFin = 0;
        if (T_Annee_emp[i] < d2[2]) avantFin = 1;
        else if (T_Annee_emp[i] == d2[2]) {
            if (T_Mois_emp[i] < d2[1]) avantFin = 1;
            else if (T_Mois_emp[i] == d2[1]) {
                if (T_Jour_emp[i] <= d2[0]) avantFin = 1;
            }}
        if (apresDebut == 1 && avantFin == 1) {
            if (T_Retourne[i] == 0) {
                int indL = rechercherLivreParNumero(T_NLivre_emprunt[i]);
                if (indL != -1) T_Nbr_exp[indL]++;
            }
        } else {
            strcpy(T_CIN[k], T_CIN[i]);
            T_NLivre_emprunt[k] = T_NLivre_emprunt[i];
            T_Jour_emp[k] = T_Jour_emp[i];
            T_Mois_emp[k] = T_Mois_emp[i];
            T_Annee_emp[k] = T_Annee_emp[i];
            T_Jour_ret[k] = T_Jour_ret[i];
            T_Mois_ret[k] = T_Mois_ret[i];
            T_Annee_ret[k] = T_Annee_ret[i];
            T_Retourne[k] = T_Retourne[i];
            k++;
        }
        i++;}
    nombre_emprunts = k;
    Beep(1500,150);
    printf("\033[32m Suppression terminee. Emprunts restants : %d\033[0m\n", nombre_emprunts);
}
void initialiserEmprunts() {
    int i = 0;
    char cin_init[10][MAX_CIN] = {
        "12345678", "87654321", "11223344", "55667788", "99887766",
        "11112222", "22223333", "33334444", "44445555", "55556666"
    };
    int livres_init[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int J_emp[10] = {10, 5, 12, 3, 20, 7, 25, 14, 1, 9};
    int M_emp[10] = {1,  2, 3,  4, 5,  6,  7,  8,  9, 10};
    int A_emp[10] = {2022,2024,2023,2025,2020,2023,2025,2021,2022,2025};

    int J_ret[10] = {25, 20, 27, 18, 30, 22, 29, 28, 16, 24};
    int M_ret[10] = {1,  2, 3,  4, 5,  6,  7,  8,  9, 10};
    int A_ret[10] = {2022,2024,2023,2025,2020,2023,2025,2021,2022,2025};

    i = 0;
    while (i < 10) {
        strcpy(T_CIN[i], cin_init[i]);
        T_NLivre_emprunt[i] = livres_init[i];
        T_Jour_emp[i] = J_emp[i]; T_Mois_emp[i] = M_emp[i]; T_Annee_emp[i] = A_emp[i];
        T_Jour_ret[i] = J_ret[i]; T_Mois_ret[i] = M_ret[i]; T_Annee_ret[i] = A_ret[i];
        T_Retourne[i] = 0;

        int k = 0;
        int found = -1;
        while (k < nombre_livres && found == -1) {
            if (T_NLivre[k] == livres_init[i]) found = k;
            k++;
        }
        if (found != -1 && T_Nbr_exp[found] > 0) T_Nbr_exp[found]--;

        i++;
    }
    nombre_emprunts = 10;
}
//fonction pour afficher le menu des emprunts
void afficherMenuEmprunts() {
    int choix;
    do {
            system("cls");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||-----------------------------                    GESTION DES EMPRUNTS               --------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||------------------------------                    veuillez choisir                   -------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||                                        1. Ajouter un emprunt                                                             ||\033[0m\n");
        printf("\n\033[36m||                                        2. Consulter emprunts adherent                                                    ||\033[0m\n");
        printf("\n\033[36m||                                        3. Enregistrer retour livre                                                       ||\033[0m\n");
        printf("\n\033[36m||                                        4. Afficher emprunts en cours                                                     ||\033[0m\n");
        printf("\n\033[36m||                                        5. Afficher livres en retard                                                      ||\033[0m\n");
        printf("\n\033[36m||                                        6. Afficher emprunts par date retour                                              ||\033[0m\n");
        printf("\n\033[36m||                                        7. Supprimer emprunts par periode                                                 ||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[36m||                                        8.  MENU PRINCIPAL                                                                ||\033[0m\n");
        printf("\n\033[36m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        choix = controlerSaisieEntier("Votre choix (1-8) : ", 1, 8);
        switch(choix) {
            case 1:
                system("cls");
                ajouterEmprunt();
                system("pause");
                break;
            case 2:
                system("cls");
                consulterEmpruntsAdherent();
                system("pause");
                break;
            case 3:
                system("cls");
                enregistrerRetourLivre();
                system("pause");
                break;
            case 4:
                system("cls");
                afficherEmpruntsEnCours();
                system("pause");
                break;
            case 5:
                system("cls");
                afficherLivresEnRetard();
                system("pause");
                break;
            case 6:
                system("cls");
                afficherEmpruntsParDateRetour();
                system("pause");
                break;
            case 7:
                system("cls");
                supprimerEmpruntsParPeriode();
                system("pause");
                break;
            case 8:
                system("cls");
                printf("\n Retour au menu principal...\n");
                break;
    }} while (choix != 8);}
//  ==================== PARTIE 3 - STATISTIQUES ====================
void compterlivreadherentemprunts(int T_Nbr_exp[], int nombre_livre, char T_CIN[][MAX_CIN], int nombre_emprunts)
{
    int i, j;
    int total_livres = 0;

    for (i = 0; i < nombre_livre; i++)
    {
        total_livres = total_livres + T_Nbr_exp[i];
    }
    int Nbre_Adherents = 0;
    char CIN_deja[100][20];

    for (i = 0; i < nombre_emprunts; i++)
    {
        int existe = 0;

        for (j = 0; j < Nbre_Adherents; j++)
        {
            if (strcmp(CIN_deja[j], T_CIN[i]) == 0)
            {
                existe = 1;}
        }
        if (existe == 0)
        {
            strcpy(CIN_deja[Nbre_Adherents], T_CIN[i]);
            Nbre_Adherents = Nbre_Adherents + 1;
        }
    }
    printf("\033[36m Nombre total de livres      : %d\033[0m\n", total_livres);
    printf(" \033[36m Nombre total d'adherents    : %d\033[0m\n", Nbre_Adherents);
    printf(" \033[36m Nombre total d'emprunts     : %d\033[0m\n", nombre_emprunts);
}
void afficherlivreplusempruntes(int T_NLivre[], char T_Titre[][100], int nombre_livre)
{
    int i, j;
    int nbre_fois[100];

    for (i = 0; i < nombre_livre; i++)
    {
        nbre_fois[i] = 0;
    }
    for (i = 0; i < nombre_emprunts; i++)
    {
        int num = T_NLivre_emprunt[i];

        for (j = 0; j < nombre_livre; j++)
        {
            if (T_NLivre[j] == num)
            {
                nbre_fois[j] = nbre_fois[j] + 1;
            }}}

    int maximum = 0;
    for (i = 0; i < nombre_livre; i++)
    {
        if (nbre_fois[i] > maximum)
        {
            maximum = nbre_fois[i];
        }}
    printf("\033[35m \nLes livres les plus empruntes sont :\033[0m\n");

    for (i = 0; i < nombre_livre; i++)
    {
        if (nbre_fois[i] == maximum && maximum > 0)
        {
            printf("\033[36m %s (emprunte %d fois)\033[0m\n", T_Titre[i], nbre_fois[i]);
        }}}
void afficherlivrejamaisemprunte(int T_NLivre[], char T_Titre[][100], int nombre_livre)
{
    int i, j;
    int nbre_fois[100];

    for (i = 0; i < nombre_livre; i++)
    {
        nbre_fois[i] = 0;}
    for (i = 0; i < nombre_emprunts; i++)
    {
        int num = T_NLivre_emprunt[i];

        for (j = 0; j < nombre_livre; j++)
        {
            if (T_NLivre[j] == num)
            {
                nbre_fois[j] = nbre_fois[j] + 1;
            }}}
    printf("\033[35m\nLivres jamais empruntes :\033[0m\n");

    int trouve = 0;

    for (i = 0; i < nombre_livre; i++)
    {
        if (nbre_fois[i] == 0)
        {
            printf("\033[36m %s (Numero %d)\033[0m\n", T_Titre[i], T_NLivre[i]);
            trouve = 1;
        }
    }
    if (trouve == 0)
    {
        printf("\033[36m Tous les livres ont ete empruntes au moins une fois.\033[0m\n");
    }}

 int dateDansPeriode(int j1, int m1, int a1, int j2, int m2, int a2)
{
    int resultat = 1;
    int maxJ1, maxJ2;

    if (m1 < 1 || m1 > 12)
        resultat = 0;
    if (m2 < 1 || m2 > 12)
        resultat = 0;

    if (m1 == 1 || m1 == 3 || m1 == 5 || m1 == 7 || m1 == 8 || m1 == 10 || m1 == 12)
        maxJ1 = 31;
    else if (m1 == 4 || m1 == 6 || m1 == 9 || m1 == 11)
        maxJ1 = 30;
    else
        maxJ1 = 28;

    if (m2 == 1 || m2 == 3 || m2 == 5 || m2 == 7 || m2 == 8 || m2 == 10 || m2 == 12)
        maxJ2 = 31;
    else if (m2 == 4 || m2 == 6 || m2 == 9 || m2 == 11)
        maxJ2 = 30;
    else
        maxJ2 = 28;
    if (j1 < 1 || j1 > maxJ1)
        resultat = 0;
    if (j2 < 1 || j2 > maxJ2)
        resultat = 0;

    if (a1 < 1 || a2 < 1)
        resultat = 0;
    if (resultat == 1)
    {
        if (a2 < a1)
            resultat = 0;
        else if (a2 == a1 && m2 < m1)
            resultat = 0;
        else if (a2 == a1 && m2 == m1 && j2 < j1)
            resultat = 0;
    }
    return resultat;
}
void afficherlivreplusemprunte_periode()
{
    int Ji, Mi, Ai;
    int Jf, Mf, Af;
    int i, j, max_emprunt = 0;
    int nbre_fois[MAX_LIVRES];


    for (i = 0; i < nombre_livres; i++)
        nbre_fois[i] = 0;

    do {
        printf("\033[34m Entrer la date de debut de la periode :\033[0m\n");
        printf("\033[36m Jour: \033[0m");
        scanf("%d", &Ji);
        printf("\033[36m Mois: \033[0m");
        scanf("%d", &Mi);
        printf("\033[36m Annee: \033[0m");
        scanf("%d", &Ai);
    } while (!dateDansPeriode(Ji, Mi, Ai, Ji, Mi, Ai));

    do {
        printf("\033[34m \nEntrer la date de fin de la periode :\033[0m\n");
        printf("\033[36m Jour:\033[0m "); scanf("%d", &Jf);
        printf("\033[36m Mois: \033[0m"); scanf("%d", &Mf);
        printf("\033[36m Annee: \033[0m"); scanf("%d", &Af);
    } while (!dateDansPeriode(Ji, Mi, Ai, Jf, Mf, Af));


    for (j = 0; j < nombre_emprunts; j++)
    {
        if (dateDansPeriode(Ji, Mi, Ai, T_Jour_emp[j], T_Mois_emp[j], T_Annee_emp[j]) &&
            dateDansPeriode(T_Jour_emp[j], T_Mois_emp[j], T_Annee_emp[j], Jf, Mf, Af))
        {


            for (i = 0; i < nombre_livres; i++)
            {
                if (T_NLivre[i] == T_NLivre_emprunt[j])
                    nbre_fois[i]++;}}}
    for (i = 0; i < nombre_livres; i++)
        if (nbre_fois[i] > max_emprunt)
            max_emprunt = nbre_fois[i];

    if (max_emprunt == 0)
    {Beep(300,200);
        printf("\033[31m Aucun livre n'a ete emprunte dans cette periode.\033[0m\n");
        return;
    }

    printf("\033[35m Livre(s) le(s) plus emprunte(s) de %02d/%02d/%04d a %02d/%02d/%04d (%d emprunts) :\033[0m\n",Ji, Mi, Ai, Jf, Mf, Af, max_emprunt);

    for (i = 0; i < nombre_livres; i++)
    {
        if (nbre_fois[i] == max_emprunt)
           printf(" \033[36m %s (numero: %d)\033[0m\n", T_Titre[i], T_NLivre[i]);}

}
void afficher_emprunteurs_plus_frequents(char T_CIN[][MAX_CIN], int nombre_emprunts)
{
    char CIN_unique[200][MAX_CIN];
    int nb_emprunts_par_CIN[200];
    int nb_adherents = 0;
    int i, j, existe;
    for (i = 0; i < 200; i++)
    {
        nb_emprunts_par_CIN[i] = 0;
        CIN_unique[i][0] = '\0';}

    for (i = 0; i < nombre_emprunts; i++)
    {
        existe = 0;
        for (j = 0; j < nb_adherents; j++)
        {
            if (strcmp(CIN_unique[j], T_CIN[i]) == 0)
            {
                existe = 1;
            }}
        if (existe == 0)
        {
            strcpy(CIN_unique[nb_adherents], T_CIN[i]);
            nb_adherents = nb_adherents + 1;
        }}

    for (i = 0; i < nb_adherents; i++)
    {
        for (j = 0; j < nombre_emprunts; j++)
        {
            if (strcmp(CIN_unique[i], T_CIN[j]) == 0)
            {
                nb_emprunts_par_CIN[i] = nb_emprunts_par_CIN[i] + 1;
            }
    }}

    int maximum = 0;
    for (i = 0; i < nb_adherents; i++)
    {
        if (nb_emprunts_par_CIN[i] > maximum)
        {
            maximum = nb_emprunts_par_CIN[i];
        }}
    printf("\033[35m\nLes emprunteurs les plus frequents :\033[0m\n");

    if (maximum == 0)
    {Beep(300,200);
        printf("\033[31m Aucun emprunt trouve!!!\033[0m\n");
    }
    else{
        for (i = 0; i < nb_adherents; i++)
        {
            if (nb_emprunts_par_CIN[i] == maximum)
            {
                printf("\033[36m CIN %s : %d emprunts\033[0m\n", CIN_unique[i], maximum);
            }}}}
void affichermenustatistiques() {
    int choix;
    do{
            system("cls");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||-----------------------------                   STATISTIQUES              ------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||------------------------------                    veuillez choisir                   -------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||                                        1. AFFICHER LE NOMBRE TOTAL DE LIVRES, D'ADHERENTS ET D'EMPRUNTS                  ||\033[0m\n");
        printf("\n\033[34m||                                        2. AFFICHER LE(S) LIVRE(S) LE(S) PLUS EMPRUNTE(S)                                 ||\033[0m\n");
        printf("\n\033[34m||                                        3. AFFICHER LE(S) LIVRE(S) JAMAIS EMPRUNTE(S)                                     ||\033[0m\n");
        printf("\n\033[34m||                                        4. AFFICHER LE(S)LIVRE(S)LE(S)PLUS EMPRUNTE(S)DANS UNE PERIODE DONNEE             ||\033[0m\n");
        printf("\n\033[34m||                                        5. AFFICHER LE(S) EMPRUNTEUR(S) LE(S) PLUS FREQUENT(S)                            ||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[34m||                                        6.  MENU PRINCIPAL .                                                               ||\033[0m\n");
        printf("\n\033[34m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
choix = controlerSaisieEntier("Veuillez choisir une option (1-6): ", 1, 6);

        switch (choix) {
             case 1:
                 system("cls");
                 compterlivreadherentemprunts( T_Nbr_exp, nombre_livres, T_CIN, nombre_emprunts);
                 system("pause");
             break;
             case 2:
                 system("cls");
               afficherlivreplusempruntes(T_NLivre,  T_Titre,  nombre_livres);
               system("pause");
             break;
             case 3:
                 system("cls");
                 afficherlivrejamaisemprunte(T_NLivre,  T_Titre,  nombre_livres);
                 system("pause");
             break;
             case 4:
                 system("cls");
                afficherlivreplusemprunte_periode( T_NLivre,  T_Titre,  nombre_livres);
                system("pause");
             break;
             case 5:
                 system("cls");
                afficher_emprunteurs_plus_frequents( T_CIN, nombre_emprunts);
                system("pause");
            break;
            case 6:
                system("cls");
                 printf(" \n Retour au menu principal \n ");
             }
             }while (choix !=6);
            }
// Fonction pour afficher le menu principal
void afficherMenuPrincipal() {
    int choix;
    do {
            system("cls");
          printf("\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||---------------------------BIENVENUE DANS LE MENU PRINCIPAL DE LA BIBLIOTHEQUE--------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------          veuillez choisir         -------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
      printf("\n\033[1;35m||                                     1. GESTION DE LA BIBLIOTHEQUE                                                        ||\033[0m\n");
        printf("\n\033[36m||                                     2. GESTION DES EMPRUNTS                                                              ||\033[0m\n");
        printf("\n\033[34m||                                     3. STATISTIQUES                                                                      ||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        printf("\n\033[35m||                                     4. QUITER L'APPLICATION                                                              ||\033[0m\n");
        printf("\n\033[35m||--------------------------------------------------------------------------------------------------------------------------||\033[0m\n");
        choix = controlerSaisieEntier("Votre choix (1-4) : ", 1, 4);

        switch(choix) {
            case 1:
                system("cls");
                afficherMenuGestion();
                system("pause");
                break;
            case 2 :
                system("cls");
                afficherMenuEmprunts();
                system("pause");
                break;
            case 3:
                system("cls");
                affichermenustatistiques();
                system("pause");
                 break;
            case 4 :
                system("cls");
                printf(" QUITER L'APPLICATION");
                break;
        }    } while (choix != 4);}
