#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FICHIER_BIN "users.dat"
#define FICHIER_LOG "audit.log"
#define CLE_XOR 0x5A

typedef struct {
    int id;
    char username[50];
    char password[50];
    char role[20];
} Utilisateur;

void chiffrerDechiffrerXOR(char *chaine) {
    int i = 0;
    while (chaine[i] != '\0') {
        chaine[i] = chaine[i] ^ CLE_XOR;
        i++;
    }
}

void ecrireLog(const char *action, const char *username) {
    FILE *f = fopen(FICHIER_LOG, "a");
    if (f == NULL) return;

    time_t maintenant = time(NULL);
    char *dateStr = ctime(&maintenant);
    dateStr[strcspn(dateStr, "\n")] = '\0';

    fprintf(f, "[%s] ACTION: %s | USER: %s\n", dateStr, action, username);
    fclose(f);
}

void ajouterUtilisateur() {
    FILE *f = fopen(FICHIER_BIN, "ab");
    if (f == NULL) {
        printf("[-] Erreur d'ouverture du fichier binaire.\n");
        return;
    }

    Utilisateur u;
    printf("\n--- NOUVEL UTILISATEUR ---\n");
    printf("ID : ");
    scanf("%d", &u.id);
    printf("Nom d'utilisateur : ");
    scanf("%s", u.username);
    printf("Mot de passe : ");
    scanf("%s", u.password);
    printf("Role (ADMIN / USER) : ");
    scanf("%s", u.role);

    chiffrerDechiffrerXOR(u.password);

    fwrite(&u, sizeof(Utilisateur), 1, f);
    fclose(f);

    ecrireLog("CREATION_COMPTE", u.username);
    printf("[+] Utilisateur enregistre et chiffre dans %s !\n", FICHIER_BIN);
}

void afficherUtilisateurs() {
    FILE *f = fopen(FICHIER_BIN, "rb");
    if (f == NULL) {
        printf("[-] Aucune base de donnees trouvee.\n");
        return;
    }

    Utilisateur u;
    printf("\n--- UTILISATEURS ENREGISTRES (users.dat) ---\n");
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1) {
        printf("ID: %d | User: %s | Role: %s | Hash XOR: %s\n", u.id, u.username, u.role, u.password);
    }
    fclose(f);
}

int verifierConnexion(const char *user, const char *pass) {
    FILE *f = fopen(FICHIER_BIN, "rb");
    if (f == NULL) return 0;

    char passChiffre[50];
    strcpy(passChiffre, pass);
    chiffrerDechiffrerXOR(passChiffre);

    Utilisateur u;
    while (fread(&u, sizeof(Utilisateur), 1, f) == 1) {
        if (strcmp(u.username, user) == 0 && strcmp(u.password, passChiffre) == 0) {
            fclose(f);
            ecrireLog("CONNEXION_REUSSIE", user);
            return 1;
        }
    }

    fclose(f);
    ecrireLog("ECHEC_CONNEXION", user);
    return 0;
}

int main() {
    int choix;
    do {
        printf("\n==============================\n");
        printf("   SECURE USER VAULT (C)\n");
        printf("==============================\n");
        printf("1. Ajouter un utilisateur (Binaire + XOR)\n");
        printf("2. Lister les utilisateurs (Lecture Binaire)\n");
        printf("3. Tester une connexion (Auth + Log Texte)\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterUtilisateur(); break;
            case 2: afficherUtilisateurs(); break;
            case 3: {
                char u[50], p[50];
                printf("Username : "); scanf("%s", u);
                printf("Password : "); scanf("%s", p);
                if (verifierConnexion(u, p)) printf("[+] Acces autorise ! Bienvenue %s.\n", u);
                else printf("[-] Acces refuse : identifiants incorrects.\n");
                break;
            }
            case 0: printf("Fermeture du coffre-fort.\n"); break;
            default: printf("[!] Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}