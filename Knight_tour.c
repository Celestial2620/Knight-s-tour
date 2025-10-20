#include <stdio.h>
#include <stdbool.h>

// Definerer brættets størrelse som 4x4
#define STØRRELSE 4

// Definerer en struktur for et træk
typedef struct {
    int x;
    int y;
} Træk;

// Alle mulige træk for en springer (ridder)
const Træk mulige_træk[8] = {
    {2, 1}, {1, 2}, {-1, 2}, {-2, 1},
    {-2, -1}, {-1, -2}, {1, -2}, {2, -1}
};

// Global variabel til at tælle antal besøgte felter
int maks_besøgte_felter = 0;
int bedste_bræt[STØRRELSE][STØRRELSE];

// Funktion til at tjekke om et træk er lovligt
bool er_træk_gyldigt(int x, int y, int bræt[STØRRELSE][STØRRELSE]) {
    return (x >= 0 && x < STØRRELSE && 
            y >= 0 && y < STØRRELSE && 
            bræt[x][y] == -1);
}

// Funktion til at løse Knight's Tour problemet
void løs_knights_tour(int x, int y, int træk_nummer, int bræt[STØRRELSE][STØRRELSE]) {
    // Opdater bedste løsning hvis nødvendigt
    if (træk_nummer > maks_besøgte_felter) {
        maks_besøgte_felter = træk_nummer;
        // Gem den bedste brættilstand
        for (int i = 0; i < STØRRELSE; i++) {
            for (int j = 0; j < STØRRELSE; j++) {
                bedste_bræt[i][j] = bræt[i][j];
            }
        }
    }
    
    // Prøv alle mulige træk fra nuværende position
    for (int i = 0; i < 8; i++) {
        int næste_x = x + mulige_træk[i].x;
        int næste_y = y + mulige_træk[i].y;
        
        if (er_træk_gyldigt(næste_x, næste_y, bræt)) {
            // Lav trækket
            bræt[næste_x][næste_y] = træk_nummer;
            
            // Prøv rekursivt at løse resten
            løs_knights_tour(næste_x, næste_y, træk_nummer + 1, bræt);
            
            // Backtracking - fortryd trækket
            bræt[næste_x][næste_y] = -1;
        }
    }
}

// Funktion til at vise brættet
void vis_bræt(int bræt[STØRRELSE][STØRRELSE]) {
    printf("\nBedste Knight's Tour på %dx%d bræt:\n\n", STØRRELSE, STØRRELSE);
    for (int i = 0; i < STØRRELSE; i++) {
        for (int j = 0; j < STØRRELSE; j++) {
            if (bræt[i][j] == -1) {
                printf("  .");  //  Punkt for ikke-besøgte felter
            } else {
                printf("%3d", bræt[i][j]);
            }
        }
        printf("\n");
    }
    printf("\nAntal besøgte felter: %d ud af %d\n", maks_besøgte_felter, STØRRELSE * STØRRELSE);
}

// Funktion til at nulstille brættet
void nulstil_bræt(int bræt[STØRRELSE][STØRRELSE]) {
    for (int i = 0; i < STØRRELSE; i++) {
        for (int j = 0; j < STØRRELSE; j++) {
            bræt[i][j] = -1;  // -1 betyder "ikke besøgt"
        }
    }
}

int main() {
    printf("=== Knight's Tour på 4x4 Bræt ===\n");
    printf("Bemærk: På 4x4 findes der ikke komplet Knight's Tour!\n\n");
    
    int bræt[STØRRELSE][STØRRELSE];
    
    // Nulstil brættet
    nulstil_bræt(bræt);
    
    // Startposition (0,0)
    int start_x = 0, start_y = 0;
    bræt[start_x][start_y] = 0;  // Starttræk er nummer 0
    
    printf("Starter fra position (%d, %d)\n", start_x, start_y);
    
    // Prøv at løse problemet
    løs_knights_tour(start_x, start_y, 1, bræt);
    
    // Vis den bedste løsning
    vis_bræt(bedste_bræt);
    
    // Vis nogle facts om 4x4 Knight's Tour
    printf("\nFakta om Knight's Tour på 4x4:\n");
    printf("- Komplet tour (16 felter) er UMULIG på 4x4 bræt\n");
    printf("- Længst mulige tour er typisk 10-12 felter\n");
    printf("- Springeren kan ikke nå alle felter pga. brættets lille størrelse\n");
    
    return 0;
}
