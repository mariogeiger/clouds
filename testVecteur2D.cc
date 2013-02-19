#include "vec2.h"

using namespace std;

int main()
{
    vec2 vect1;
    vec2 vect2;
    vec2 vect3;

    /* Les deux prochaines lignes de code :
 *     (1) peuvent tout à fait s'écrire très différement si vous avez
 *         fait d'autres choix d'implémentation (tout aussi licites !)
 *
 *    (2) pourraient être écrites avec des manipulateurs (set)
 *
 *    (3) seront de toutes façons revue la semaine prochaine (constructeurs)
 */
    vect1.x = 1.0; vect1.y = 2.0;  // v1 = (1.0, 2.0)
    vect2.x = 2.6; vect2.y = 3.5;  // v2 = (2.6, 3.5)

    vect3 = vect1;

    cout << "Vecteur 1 : ";
    cout << vect1;
    cout << endl;

    cout << "Vecteur 2 : ";
    cout << vect2;
    cout << endl;

    cout << "Le vecteur 1 est ";
    if (vect1 == vect2) {
        cout << "égal au";
    } else {
        cout << "différent du";
    }
    cout << " vecteur 2," << endl << "et est ";
    if (vect1 != vect3) {
        cout << "différent du";
    } else {
        cout << "égal au";
    }
    cout << " vecteur 3." << endl;
}
