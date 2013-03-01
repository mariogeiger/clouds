#include "vec2.hh"

using namespace std;

int main()
{
    vec2 vect1;
    vec2 vect2;
    vec2 vect3;

    /* Les deux prochaines lignes de code :
 *     (1) peuvent tout  fait s'crire trs diffrement si vous avez
 *         fait d'autres choix d'implmentation (tout aussi licites !)
 *
 *    (2) pourraient tre crites avec des manipulateurs (set)
 *
 *    (3) seront de toutes faons revue la semaine prochaine (constructeurs)
 */
    vect1.x = 1.0; vect1.y = 2.0;  // v1 = (1.0, 2.0)
    vect2.x = 2.6; vect2.y = 3.5;  // v2 = (2.6, 3.5)

    vect3 = vect1;

    cout << "Vecteur 1 : ";
    cout << vect1;
    cout << endl;

    cout << "Vecteur 2 : " << vect2 << endl;

    cout << "Le vecteur 1 est ";
    if (vect1 == vect2) {
        cout << "gal au";
    } else {
        cout << "diffrent du";
    }
    cout << " vecteur 2," << endl << "et est ";
    if (vect1 != vect3) {
        cout << "diffrent du";
    } else {
        cout << "gal au";
    }
    cout << " vecteur 3." << endl;
}
