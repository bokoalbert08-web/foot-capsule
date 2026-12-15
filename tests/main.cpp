// Lance tous les tests de regles/. Le code de sortie est le nombre de
// vérifications échouées : 0 veut dire que tout passe.

int TestFixe();
int TestMonde();
int TestReseau();

int main() {
    int echecs = 0;
    echecs += TestFixe();
    echecs += TestMonde();
    echecs += TestReseau();
    return echecs;
}
