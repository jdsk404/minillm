#ifndef KB_H
#define KB_H

/* Base de connaissances : mots-cles (sans accents) / titre / reponse.
   Tout en ASCII : la police de la NumWorks ne gere pas les accents. */
typedef struct {
  const char *kw;
  const char *title;
  const char *body;
} entry_t;

static const entry_t KB[] = {
  {"derivee deriver derive pente tangente derivation",
   "Derivees usuelles",
   "(x^n)' = n x^(n-1)\n(e^x)' = e^x    (ln x)' = 1/x\n(sin)' = cos    (cos)' = -sin\n"
   "(uv)' = u'v + uv'\n(u/v)' = (u'v - uv')/v^2\n(u o v)' = v' . u'(v)\n"
   "Tangente en a : y = f'(a)(x-a) + f(a)"},

  {"primitive integrale integrer aire integration",
   "Primitives et integrales",
   "x^n -> x^(n+1)/(n+1)\n1/x -> ln|x|    e^x -> e^x\nsin -> -cos    cos -> sin\n"
   "Integrale de a a b de f = F(b) - F(a)\nIPP : int u v' = [uv] - int u' v"},

  {"second degre trinome polynome discriminant delta racine racines equation parabole",
   "Second degre ax^2+bx+c",
   "delta = b^2 - 4ac\ndelta>0 : x = (-b +- sqrt(delta)) / 2a\ndelta=0 : x = -b/2a\ndelta<0 : pas de racine reelle\n"
   "Somme des racines = -b/a\nProduit = c/a\nSommet : x = -b/2a"},

  {"trigonometrie cosinus sinus tangente angle radian degre cercle trigonometrique cos sin tan",
   "Trigonometrie",
   "cos^2 + sin^2 = 1    tan = sin/cos\ncos(a+b) = cos a cos b - sin a sin b\nsin(a+b) = sin a cos b + cos a sin b\n"
   "cos2a = 2cos^2 a - 1\nsin2a = 2 sin a cos a\npi/6 : cos=sqrt3/2 sin=1/2\npi/4 : sqrt2/2\npi/3 : cos=1/2 sin=sqrt3/2"},

  {"limite limites infini asymptote croissance comparee",
   "Limites usuelles",
   "ln(x)/x -> 0 en +inf\ne^x/x -> +inf en +inf\nx e^x -> 0 en -inf\nsin(x)/x -> 1 en 0\n"
   "(e^x - 1)/x -> 1 en 0\nln(1+x)/x -> 1 en 0\nCroissances comparees : e^x > x^n > ln x"},

  {"suite arithmetique raison terme somme",
   "Suite arithmetique",
   "u(n+1) = u(n) + r\nu(n) = u(0) + n r\nu(n) = u(p) + (n-p) r\n"
   "Somme u(0)..u(n) = (n+1)(u(0)+u(n))/2\n1+2+...+n = n(n+1)/2"},

  {"suite geometrique raison terme somme",
   "Suite geometrique",
   "u(n+1) = q u(n)\nu(n) = u(0) q^n\nSomme u(0)..u(n) = u(0)(1-q^(n+1))/(1-q)\n"
   "Converge si -1<q<1 (limite 0)"},

  {"probabilite probabilites binomiale loi esperance variance conditionnelle independance",
   "Probabilites",
   "P(A u B) = P(A)+P(B)-P(A n B)\nP(A|B) = P(A n B)/P(B)\nIndependants : P(A n B)=P(A)P(B)\n"
   "Binomiale B(n,p) :\nP(X=k) = C(n,k) p^k (1-p)^(n-k)\nE(X)=np    V(X)=np(1-p)\n"
   "Calc : app Probabilites"},

  {"statistique statistiques moyenne mediane variance ecart type quartile",
   "Statistiques",
   "Moyenne = somme(x_i n_i)/N\nVariance = moyenne(x^2) - moyenne^2\nEcart-type = sqrt(variance)\n"
   "Mediane : valeur qui coupe l'effectif en 2\nQ1 : 25% ; Q3 : 75%\nApp Statistiques : listes + regression"},

  {"aire volume cercle sphere cylindre cone disque perimetre surface geometrie",
   "Aires et volumes",
   "Disque : A = pi r^2  P = 2 pi r\nSphere : V = 4/3 pi r^3  A = 4 pi r^2\nCylindre : V = pi r^2 h\n"
   "Cone : V = pi r^2 h / 3\nPyramide : V = B h / 3\nTriangle : A = b h / 2\nTrapeze : (B+b) h / 2"},

  {"vecteur vecteurs produit scalaire norme orthogonal colineaire",
   "Vecteurs",
   "u(x,y) v(x',y')\nu.v = xx' + yy'\nNorme |u| = sqrt(x^2+y^2)\nu.v = |u||v| cos(theta)\n"
   "Orthogonaux : u.v = 0\nColineaires : xy' - x'y = 0\nAB(xB-xA, yB-yA)"},

  {"complexe complexes module argument conjugue imaginaire moivre euler",
   "Nombres complexes",
   "z = a + ib    i^2 = -1\nConjugue : a - ib\nModule |z| = sqrt(a^2+b^2)\nz = r e^(i theta)\n"
   "|z1 z2| = |z1||z2|\narg(z1 z2) = arg z1 + arg z2\nMoivre : (cos t + i sin t)^n = cos nt + i sin nt"},

  {"logarithme ln exponentielle exp puissance",
   "ln et exp",
   "ln(ab) = ln a + ln b\nln(a/b) = ln a - ln b\nln(a^n) = n ln a\ne^(a+b) = e^a e^b\n"
   "e^(ln x) = x    ln(e^x) = x\nlog(x) = ln x / ln 10"},

  {"identites remarquables developper factoriser carre produit",
   "Identites remarquables",
   "(a+b)^2 = a^2 + 2ab + b^2\n(a-b)^2 = a^2 - 2ab + b^2\n(a+b)(a-b) = a^2 - b^2\n"
   "(a+b)^3 = a^3 + 3a^2 b + 3a b^2 + b^3"},

  {"pourcentage pourcentages evolution coefficient multiplicateur augmentation baisse taux",
   "Pourcentages",
   "Evolution t% : coeff = 1 + t/100\nValeur finale = V0 x coeff\nTaux = (V1 - V0)/V0\n"
   "Evolutions successives : on multiplie les coeffs\nReciproque : 1/coeff"},

  {"pythagore thales triangle rectangle hypotenuse sohcahtoa",
   "Triangle rectangle",
   "Pythagore : a^2 + b^2 = c^2\nSOHCAHTOA :\nsin = oppose/hypotenuse\ncos = adjacent/hypotenuse\n"
   "tan = oppose/adjacent\nThales : AM/AB = AN/AC = MN/BC"},

  {"puissance puissances exposant racine carree",
   "Puissances",
   "a^m a^n = a^(m+n)\na^m / a^n = a^(m-n)\n(a^m)^n = a^(mn)\n(ab)^n = a^n b^n\n"
   "a^-n = 1/a^n    a^0 = 1\nsqrt(a) = a^(1/2)"},

  {"vitesse cinematique mouvement acceleration distance chute libre mrua",
   "Cinematique",
   "v = d/t\nMRUA : v = v0 + a t\nx = x0 + v0 t + a t^2 / 2\nv^2 - v0^2 = 2 a d\n"
   "Chute libre : h = g t^2 / 2\ng = 9.81 m/s^2"},

  {"newton force masse poids dynamique loi gravitation",
   "Forces / Newton",
   "2e loi : somme F = m a\nPoids P = m g\nGravitation : F = G m1 m2 / d^2\nG = 6.674e-11\n"
   "Ressort : F = k x\nPoussee d'Archimede : rho V g"},

  {"electricite tension intensite resistance ohm puissance energie circuit loi des noeuds",
   "Electricite",
   "Ohm : U = R I\nP = U I    E = P t\nSerie : R = R1 + R2\nParallele : 1/R = 1/R1 + 1/R2\n"
   "Noeuds : somme I entrant = somme sortant\nMailles : somme U = 0\nCondensateur : Q = C U"},

  {"energie cinetique potentielle travail mecanique conservation joule",
   "Energie",
   "Ec = m v^2 / 2\nEpp = m g h\nEm = Ec + Epp\nTravail W = F d cos(a)\n"
   "Puissance P = W / t\nTheoreme Ec : delta Ec = somme W"},

  {"onde optique lumiere longueur frequence refraction descartes snell lentille",
   "Ondes et optique",
   "v = lambda f\nc = 3.00e8 m/s\nDescartes : n1 sin i1 = n2 sin i2\nn = c/v\n"
   "Lentille : 1/OA' - 1/OA = 1/f'\nGrandissement : A'B'/AB = OA'/OA"},

  {"chimie mole quantite matiere concentration masse molaire ph gaz parfait",
   "Chimie",
   "n = m/M\nC = n/V\nDilution : C1 V1 = C2 V2\npH = -log[H3O+]\n"
   "Gaz parfait : PV = nRT\nR = 8.314 J/(K mol)\nV molaire (0 C) = 22.4 L/mol"},

  {"constante constantes physique avogadro planck charge elementaire vitesse lumiere",
   "Constantes physiques",
   "g = 9.81 m/s^2\nc = 2.998e8 m/s\nNA = 6.022e23 /mol\nh = 6.626e-34 J s\n"
   "e = 1.602e-19 C\nk_B = 1.381e-23 J/K\nR = 8.314 J/(K mol)\nG = 6.674e-11"},

  {"conversion conversions unite unites kelvin celsius km h m s",
   "Conversions",
   "T(K) = T(C) + 273.15\nkm/h -> m/s : divise par 3.6\n1 L = 1 dm^3\n1 eV = 1.602e-19 J\n"
   "1 atm = 101325 Pa\n1 cal = 4.184 J\n1 bar = 1e5 Pa"},

  {"numworks calculatrice astuce app application python grapheur",
   "Astuces NumWorks",
   "Ans : dernier resultat\nTouche Toolbox : fonctions\nApp Calcul : exact + decimal\nApp Grapheur : courbes\n"
   "App Equations : systemes\nApp Python : scripts\nHome : retour au menu"}
};

#define KB_COUNT ((int)(sizeof(KB) / sizeof(KB[0])))

#endif
