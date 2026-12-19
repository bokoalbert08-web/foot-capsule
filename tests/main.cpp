// Lance tous les tests de regles/. Le code de sortie est le nombre de
// vérifications échouées : 0 veut dire que tout passe.

int TestFixe();
int TestMonde();
int TestMaths();
int TestCollisions();
int TestButs();

int main() {
    int echecs = 0;
    echecs += TestFixe();
    echecs += TestMonde();
    echecs += TestMaths();
    echecs += TestCollisions();
    echecs += TestButs();
    return echecs;
}
