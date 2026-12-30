// Lance tous les tests de regles/ et de reseau/. Le code de sortie est le nombre de
// vérifications échouées : 0 veut dire que tout passe.

int TestFixe();
int TestMonde();
int TestMaths();
int TestCollisions();
int TestButs();
int TestEvenements();
int TestReseau();
int TestCopies();
int TestSauvegarde();
int TestMiTemps();
int TestMeilleursScores();

int main() {
    int echecs = 0;
    echecs += TestFixe();
    echecs += TestMonde();
    echecs += TestMaths();
    echecs += TestCollisions();
    echecs += TestButs();
    echecs += TestEvenements();
    echecs += TestReseau();
    echecs += TestCopies();
    echecs += TestSauvegarde();
    echecs += TestMiTemps();
    echecs += TestMeilleursScores();
    return echecs;
}
