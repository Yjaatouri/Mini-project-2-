#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define red "\e[1;31m"
#define green "\e[0;32m"
#define yellow "\e[0;33m"
#define blue "\e[0;34m"
#define reset "\e[0m"

typedef struct  {
      int id;
      char nom [20];
      char num [12];
      char email [30];
} contact;

contact contacts[30] = {
    {1, "Ali",      "0612345678", "ali@gmail.com"},
    {2, "Mohammed", "0712345678", "mohammed@yahoo.fr"},
    {3, "Sara",     "0611122233", "sara@hotmail.com"},
    {4, "Youssef",  "0719988776", "youssef@gmail.com"},
    {5, "Amine",    "0614455667", "amine@yahoo.com"},
    {6, "Khadija",  "0712233445", "khadija@outlook.com"},
    {7, "Fatima",   "0617788990", "fatima@gmail.com"},
    {8, "Omar",     "0715556667", "omar@yahoo.fr"},
    {9, "Salma",    "0613334445", "salma@gmail.com"},
    {10,"Hassan",   "0719998887", "hassan@hotmail.com"}
};

int contactnum = 10;
int prochainId = 11;

int phonevalide( char s [10]) {
    if (!s) return 0;
    if (strlen(s) != 10) return 0;
    if (s[0] != '0' || (s[1] != '6' && s[1] != '7')) return 0;
    for (int i = 0; i < 10; i++) {
        if (!isdigit(s[i])) return 0;
    }
    return 1;
}
int validerEmail(char email[20]){
    bool arobascExist= false ,pointExist =false;
    int l=strlen(email),indexArobas=0,indexPoint=0;
    for(int i=0;i<l;i++){
        if(email[i]=='@'){
           indexArobas=i;
           arobascExist=true;
        }
        if(email[i]=='.'){
           indexPoint=i;
           pointExist =true;
        }
    }
    if(arobascExist==true && pointExist==true && indexArobas<indexPoint)
        return 1;
    return 0;
}
void ajouter () {
    int i, numbreajout;

    if (contactnum >= 30) {
        printf(red"Le carnet est plein!!\n"reset);
        return;
    }

    printf(yellow"Combien de contacts veux-tu ajouter? : "reset);
    scanf("%d", &numbreajout);

    if (numbreajout <= 0) {
        printf("Entre un nombre valide!!\n");
        return;
    }

    for (i = 0; i < numbreajout && contactnum < 30; i++) {
        printf("Entrer le nom : ");
        scanf(" %[^\n]", contacts[contactnum].nom);

        do {
            printf("Entrer le numéro : ");
            scanf(" %[^\n]", contacts[contactnum].num);
            if (!phonevalide(contacts[contactnum].num)) {
                printf(red"Numéro invalide! Il doit commencer par 06 ou 07 et avoir 10 chiffres.\n"reset);
            }
        } while (!phonevalide(contacts[contactnum].num));

        contacts[contactnum].id = prochainId++;
        contactnum++;
    }

    printf(green"Contact(s) bien ajouté(s)!\n"reset);
}

void affichage () {
    printf(green"+------------------------------------------------------------------+\n"reset);
    printf("+ id     | Nom             | Numéro      | Email                    |\n");
    for (int i = 0; i < contactnum; i++) {
        printf("  %d | %-15s | %-10s | %-25s\n", contacts[i].id, contacts[i].nom, contacts[i].num, contacts[i].email);
    }
}

void supprimer () {
    char schoix [20];
    int confirm;

    printf("Entrer le nom du contact pour supprimer : ");
    scanf(" %[^\n]", schoix);

    printf(yellow"Cette étape ne peut pas être annulée!!\n"reset);
    printf("1 pour confirmer || autre nombre pour annuler : ");
    scanf("%d", &confirm);

    if (confirm == 1) {
        for (int i = 0; i < contactnum; i++) {
            if (strcasecmp(contacts[i].nom, schoix) == 0) {
                for (int j = i; j < contactnum - 1; j++) {
                    contacts[j] = contacts[j + 1];
                }
                contactnum--;
                printf(green"Suppression avec succès!!\n"reset);
                return;
            }
        }
        printf(red"Contact non trouvé.\n"reset);
    } else {
        printf(green"Suppression annulée!!\n"reset);
    }
}

void modif () {
    char schoix [20];
    printf("Entrer le nom du contact pour modifier : ");
    scanf(" %[^\n]", schoix);

    for (int i = 0; i < contactnum; i++) {
        if (strcasecmp(contacts[i].nom, schoix) == 0) {
            do {
                printf("Entrer le nouveau numéro : ");
                scanf(" %[^\n]", contacts[i].num);
                if (!phonevalide(contacts[i].num)) {
                    printf(red"Numéro invalide!\n"reset);
                }
            } while (!phonevalide(contacts[i].num));

            printf(green"Contact modifié avec succès.\n"reset);
            return;
        }
    }
    printf(red"Contact non trouvé.\n"reset);
}

void recherch () {
    char schoix [20];
    printf("Entrer un nom pour afficher le contact : ");
    scanf(" %[^\n]", schoix);

    for (int i = 0; i < contactnum; i++) {
        if (strcasecmp(contacts[i].nom, schoix) == 0) {
            printf("+----------------------------------------------------------------+\n");
            printf("+ id  | Nom             | Numéro      | Email                    |\n");
            printf("  %d   | %-15s | %-10s | %-25s\n",
                   contacts[i].id, contacts[i].nom, contacts[i].num, contacts[i].email);
            return;
        }
    }
    printf(red"Contact non trouvé.\n"reset);
}

void statis () {
    int c, x = 0;
    int count06 = 0, count07 = 0;
    char schoix[20];

    printf("1. Nombre total des contacts\n");
    printf("2. Combien de fois un nom apparaît\n");
    printf("3. Combien de numéros commencent par 06 et 07\n");
    printf("Entrer ton choix : ");
    scanf("%d", &c);

    switch (c) {
        case 1:
            printf("Le nombre total des contacts est %d\n", contactnum);
            break;
        case 2:
            printf("Entrer un nom : ");
            scanf(" %[^\n]", schoix);
            for (int i = 0; i < contactnum; i++) {
                if (strcasecmp(contacts[i].nom, schoix) == 0) {
                    x++;
                }
            }
            printf("Le contact %s apparaît %d fois\n", schoix, x);
            break;
        case 3:
            for (int i = 0; i < contactnum; i++) {
                if (strncmp(contacts[i].num, "06", 2) == 0) count06++;
                if (strncmp(contacts[i].num, "07", 2) == 0) count07++;
            }
            printf("Numéros commençant par 06 : %d\n", count06);
            printf("Numéros commençant par 07 : %d\n", count07);
            break;
        default:
            printf("Entrer un choix valide!!\n");
            break;
    }
}

int main() {
    int choix;
    do {
        printf(green"\n++++++++++++++++++++++++++++++++++++++++++++\n"reset);
        printf("1. Ajouter un contact\n");
        printf("2. Afficher les contacts\n");
        printf("3. Supprimer un contact\n");
        printf("4. Modifier un contact\n");
        printf("5. Rechercher un contact\n");
        printf("6. Afficher les statistiques\n");
        printf("0. Quitter\n");
        printf(green"++++++++++++++++++++++++++++++++++++++++++++\n"reset);

        printf("Entrer votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouter(); break;
            case 2: affichage(); break;
            case 3: supprimer(); break;
            case 4: modif(); break;
            case 5: recherch(); break;
            case 6: statis(); break;
            case 0: printf("Au revoir!!\n"); break;
            default: printf(red"Choix invalide!!\n"reset); break;
        }
    } while (choix != 0);

    return 0;
}
