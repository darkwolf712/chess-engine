#include <stdbool.h>
#include <stdio.h>

typedef enum {
    vide, // ajout de vide pour les cases vides
    pion,
    tour,
    cavalier,
    roi,
    fou,
    reine,
} TypePiece;

typedef struct {
    int couleur;    // 1 pour blanc, 0 pour noir
    TypePiece type; // le type de la piece (pion, tour, etc.)
} piece;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    piece table[8][8];
} echequier;

typedef struct {
    int dx; // deplacement en ligne (delta row)
    int dy; // deplacement en colonne (delta column)
} DeplacementVector;

#define MAX_COUPS_POSSIBLES 30

typedef struct {
    Position liste_positions[MAX_COUPS_POSSIBLES]; // tableau des positions cibles
    int nb_coups; // le nombre reel de coups ajoutes dans la liste
} ListeCoups;

//constante vectorielle

const DeplacementVector VECTEURS_CARDINAUX[] = {
    {1, 0},   // bas
    {-1, 0},  // haut
    {0, 1},   // droite
    {0, -1}   // gauche
};
const int NB_VECTEURS_CARDINAUX = 4;

const DeplacementVector VECTEURS_DIAGONAUX[] = {
    {1, 1},   
    {-1, -1},  
    {-1, 1},   
    {1, -1}   
};
const int NB_VECTEURS_DIAGONAUX = 4;

const DeplacementVector VECTEURS_CAVALIER[] = {
    // {delta_ligne, delta_colonne}
    {1, 2},   // Ligne +1, Colonne +2
    {1, -2},  // Ligne +1, Colonne -2
    {-1, 2},  // Ligne -1, Colonne +2
    {-1, -2}, // Ligne -1, Colonne -2
    {2, 1},   // Ligne +2, Colonne +1
    {2, -1},  // Ligne +2, Colonne -1
    {-2, 1},  // Ligne -2, Colonne +1
    {-2, -1}  // Ligne -2, Colonne -1
};
const int NB_VECTEURS_CAVALIER = 8;

const DeplacementVector VECTEURS_ROI[] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1},  
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1} 
};
const int NB_VECTEURS_ROI = 8;


// declaration de la fonction get_nom_piece
const char* get_nom_piece(TypePiece type, int couleur) {
    // si le type est vide, retourner un espace
    if (type == vide) {
        return " ";
    }
    // si la couleur est blanche (1), retourne la piece en majuscule, sinon en minuscule pour les noirs
    if (couleur == 1) {
        // pieces blanches en majuscule
        switch (type) {
            case pion: return "P";
            case tour: return "R";
            case cavalier: return "N";
            case roi: return "K";
            case fou: return "B";
            case reine: return "Q";
            default: return "0";
        }
    } else {
        // pieces noires en minuscule
        switch (type) {
            case pion: return "p";
            case tour: return "r";
            case cavalier: return "n";
            case roi: return "k";
            case fou: return "b";
            case reine: return "q";
            default: return "0";
        }
    }
}

void init_echequier(echequier* e) {
    // initialiser toutes les cases a vide en premier
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            e->table[i][j].type = vide;
            e->table[i][j].couleur = -1; // definir une valeur qui indique 'pas de couleur' pour une case vide
        }
    }

    // initialisation des pions
    for (int i = 0; i < 8; i++) {
        e->table[1][i].couleur = 1;   // ligne 1 : pions blancs
        e->table[1][i].type = pion;

        e->table[6][i].couleur = 0;   // ligne 6 : pions noirs
        e->table[6][i].type = pion;
    }

    // initialisation des pieces blanches (ligne 0)
    e->table[0][0].couleur = 1; e->table[0][0].type = tour;
    e->table[0][1].couleur = 1; e->table[0][1].type = cavalier;
    e->table[0][2].couleur = 1; e->table[0][2].type = fou;
    e->table[0][3].couleur = 1; e->table[0][3].type = reine;
    e->table[0][4].couleur = 1; e->table[0][4].type = roi;
    e->table[0][5].couleur = 1; e->table[0][5].type = fou;
    e->table[0][6].couleur = 1; e->table[0][6].type = cavalier;
    e->table[0][7].couleur = 1; e->table[0][7].type = tour;

    // initialisation des pieces noires (ligne 7)
    e->table[7][0].couleur = 0; e->table[7][0].type = tour;
    e->table[7][1].couleur = 0; e->table[7][1].type = cavalier;
    e->table[7][2].couleur = 0; e->table[7][2].type = fou;
    e->table[7][3].couleur = 0; e->table[7][3].type = reine;
    e->table[7][4].couleur = 0; e->table[7][4].type = roi;
    e->table[7][5].couleur = 0; e->table[7][5].type = fou;
    e->table[7][6].couleur = 0; e->table[7][6].type = cavalier;
    e->table[7][7].couleur = 0; e->table[7][7].type = tour;
}

bool est_dans_echequier(int i, int j){ 
    if ((i >= 0 && i < 8) && (j >= 0 && j < 8))
        return true;
    else
        return false;
}

void afficher(echequier e) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%s ", get_nom_piece(e.table[i][j].type, e.table[i][j].couleur));
        }
        printf("\n");
    }
}


void afficher_liste_coups(ListeCoups liste) {
    if (liste.nb_coups == 0) {
        printf("  (aucun coup possible)\n");
        return;
    }

    printf("  coups possibles (%d) :\n", liste.nb_coups);
    for (int i = 0; i < liste.nb_coups; i++) {
        // affiche directement les indices ligne et colonne
        printf("    - x: %d, y: %d\n", liste.liste_positions[i].x, liste.liste_positions[i].y);
    }
}
ListeCoups coups_cavalier(echequier *e, int i, int j) {
    ListeCoups liste;
    liste.nb_coups = 0; 

    piece piece_depart = e->table[i][j]; 

    for (int w = 0 ; w < NB_VECTEURS_CAVALIER ; w++) {
        int i_b = i + VECTEURS_CAVALIER[w].dy; 
        int j_b = j + VECTEURS_CAVALIER[w].dx; 

        if (!est_dans_echequier(i_b, j_b)) {
            continue; 
        }

        piece piece_cible = e->table[i_b][j_b];

        if (piece_cible.type == vide || piece_cible.couleur != piece_depart.couleur) {
            if (liste.nb_coups < MAX_COUPS_POSSIBLES) { 
                liste.liste_positions[liste.nb_coups].x = i_b; 
                liste.liste_positions[liste.nb_coups].y = j_b; 
                liste.nb_coups++; 
            }
        }
    }
    return liste; 
}




int main() {
    echequier e;
    init_echequier(&e);
    afficher(e);
    ListeCoups cheval = coups_cavalier(&e, 6,0);
    afficher_liste_coups(cheval);
    return 0;
}