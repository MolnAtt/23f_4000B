#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>


using namespace std;

class Tanulo
{
public:
	int sorszam;
	string nev;
	string matcsop;
	string ancsop;	
	string nyelv2;
	bool nem; // fiú-e?
	int	egyuttlakok;
	int testverek;
	Tanulo(int sorszam, string nev, string matcsop, string ancsop, string nyelv2, bool nem, int egyuttlakok, int testverek) : sorszam(sorszam), nev(nev), matcsop(matcsop), ancsop(ancsop), nyelv2(nyelv2), nem(nem), egyuttlakok(egyuttlakok), testverek(testverek){}
	Tanulo() {
		sorszam = 0;
		nev = "";
		matcsop = "";
		ancsop = "";
		nyelv2 = "";
		nem = true;
		egyuttlakok = 0;
		testverek = 0;
	}
	~Tanulo(){}


};

//unordered_map<string, int> indexe; // a szótár a nevek sorszámának visszakereséséhez.

vector<string> feldarabol(string sor, char elvalasztojel) {
	stringstream ss(sor);  // a sor stringből csinalunk egy stream-et, amin végig lehet majd menni.
	string mezo; // ebbe fogjuk tölteni a beolvasott dolgokat, ezek lesznek most a mezök.
	vector<string> mezok; // ide gyujtjuk a mezőket, ezt adjuk majd vissza.

	while (getline(ss, mezo, elvalasztojel)) { // Addig menjen az olvasas, amig lehet. A getline valójában ad vissza értéket: Azt, hogy van-e még értelme folytatni az olvasást. Hamisat ad vissza, ha a végére ért.
		mezok.push_back(mezo); // a beolvasott mezőt betesszük a mezők közé.
	}
	return mezok;
}

vector<Tanulo> beolvas_tanulok(string fajlnev)
{
	ifstream file(fajlnev); // a fájl megnyitása olvasásra.
	string sor;	
	vector<Tanulo> tanulok; // ez lesz az, amit visszaadunk.

	getline(file, sor); // 1️ fejléc sor kihagyása, hiszen ez a ciklus előtt van, mindenképpen lefut. 

	// A getline olyan, mint a TryParse C#-ban. Ha van értékelhető eredmény, 
	// akkor igazat ad vissza és az eredményt a második argumentumába teszi.
	// Ha pedig nincs értékelhető eredmény, akkor hamis értéket ad vissza.
	//int i = 0;
	while (getline(file, sor)) // a getline pontosan akkor ad hamis értéket, ha a fájl végére értünk.
	{
		vector<string> sorvektor = feldarabol(sor, '\t');  // a frissen beolvasott sort feldaraboljuk tabulátor mentén.

		// most viszont ott vagyunk, hogy a stringekből néhányat számmá kell alakítanunk. C++-ban hogyan is megy ez?
		int sorszam = stoi(sorvektor[0]);  // stoi, mint StringTOInt.
		int egyuttlakok = stoi(sorvektor[6]);
		int testverek = stoi(sorvektor[7]);
		Tanulo t(sorszam, sorvektor[1], sorvektor[2], sorvektor[3], sorvektor[4], sorvektor[5] == "F", egyuttlakok, testverek);
		
		//indexe[t.nev] = i; // feltöltjük a szótárt is.
		//i++;

		tanulok.push_back(t);
	}
	return tanulok;
}

vector<vector<int>> beolvas_kapcsolatok(string fajlnev) {

	/// itt beolvassuk a nagy mátrixot

	vector<vector<string>> matrix = vector<vector<string>>();
	ifstream file(fajlnev); // a fájl megnyitása olvasásra.

	string sor;

	// most nem hagyunk kis sort, mert itt egyből a mátrix jön

	while (getline(file, sor)) // A fájl végéig megyünk.
	{
		vector<string> sorvektor = feldarabol(sor, '\t'); 
		matrix.push_back(sorvektor);
	}

	// mire ideérünk, létezik a 36x36-os mátrixunk stringekkel ("0" és "1" van benne)

	/// itt pedig csúcslistás gráfot csinálunk belőle

	int N = matrix.size(); // hány sor van a mátrixban

	vector<vector<int>> kapcsolatok(N, vector<int>()); // csinálunk egy ugyanekkora vektort, amiben üres vektorok vannak

	for (int i = 0; i < N; i++) {
		//cout << "Adja meg a tanulo sorat a matrixban: ";
		for (int j = 0; j < N; j++) {
			if (matrix[i][j]=="1") // ha a mátrix i-edik sorának j-dik oszlopa 1-es, ...
			{
				kapcsolatok[i].push_back(j);  // akkor az i-edik tanuló bejelölte a j-t, azaz a j-t beletesszük i szomszédai közé.
			}
		}
	}

	return kapcsolatok;
}


// mostantól minden függvény olyan lesz, hogy beadod neki a gráfot és esetleg a tanulók listáját is! Bár valójában szerintem elég lesz mindenhol az a szótár...

bool baratok_e(string nev1, string nev2, vector<vector<int>> kapcsolatok, unordered_map<string,int> indexe) {
	// megkeressük a két tanuló sorszámát
	int i1 = indexe[nev1];
	int i2 = indexe[nev2];
	// megnézzük, hogy az i1-hez tartozó kapcsolatok között benne van-e az i2
	for (int szomszed : kapcsolatok[i1]) {
		if (szomszed == i2) {
			return true; // ha benne van, akkor egyik barátok.
		}
	}
	return false; // ha nem találtuk meg, akkor nem barátok
}

int megszamol(string nev, vector<vector<int>> kapcsolatok, unordered_map<string, int> indexe) {

	int start = indexe[nev];

	stack<int> tennivalok;

	tennivalok.push(start);


	int db = 0;


	// 3 szín: feldolgozatlan
	const int fekete = 0;  // nem is láttuk még soha
	const int kek = 1;     // sorban áll / veremben áll
	const int zold = 2;    // készen vagyunk

	vector<int> szinezes(kapcsolatok.size(), fekete);


	while (!tennivalok.empty())
	{
		// levesszük a tennivalót
		int tennivalo = tennivalok.top();
		tennivalok.pop();

		// feldolgozzuk a tennivalót
		db++;
		szinezes[tennivalo] = zold;

		// új tennivalókat veszünk fel


		// ciklus
		for (auto& szomszed : kapcsolatok[tennivalo])
		{
			if (szinezes[szomszed] == fekete)
			{
				tennivalok.push(szomszed);
				szinezes[szomszed] = kek;
			}
		}
	}
	return db;
}

vector<int> legrovidebb_ut(string honnan_nev, string hova_nev, vector<vector<int>> kapcsolatok, unordered_map<string, int> indexe) {

	int start = indexe[honnan_nev];
	int end = indexe[hova_nev];

	queue<int> tennivalok; // sor kell legyen, mert a legrövidebb út csak sorral működik!

	tennivalok.push(start);

	vector<int> honnan(kapcsolatok.size(), -1); // a csúcsok 0-ától számozódnak, tehát egy ettől különböző elemmel kell feltölteni a honnan vektort.

	// 3 szín: feldolgozatlan
	const int fekete = 0;  // nem is láttuk még soha
	const int kek = 1;     // sorban áll / veremben áll
	const int zold = 2;    // készen vagyunk

	vector<int> szinezes(kapcsolatok.size(), fekete);


	while (!tennivalok.empty())
	{
		// levesszük a tennivalót
		int tennivalo = tennivalok.front();
		tennivalok.pop();

		// feldolgozzuk a tennivalót

		if (tennivalo == end)
		{
			return legrovidebb_ut_kiszamitasa(honnan);
		}
		szinezes[tennivalo] = zold;

		// új tennivalókat veszünk fel


		// ciklus : itt látni rá az élekre! Arra, hogy ki honnan jött!
		for (auto& szomszed : kapcsolatok[tennivalo])
		{
			if (szinezes[szomszed] == fekete)
			{
				tennivalok.push(szomszed);
				szinezes[szomszed] = kek;
				honnan[szomszed] = tennivalo;  // itt címkézzük fel, hogy kit honnan értünk el ELŐSZÖR (először, mert az if-ben van!)
			}
		}
	}
	return vector<int>(); // nem találtuk meg a célt
}

int main()
{

	vector<Tanulo> tanulok = beolvas_tanulok("tanulok.tsv");
	vector<vector<int>> kapcsolatok = beolvas_kapcsolatok("kapcsolatok.tsv");

	unordered_map<string, int> indexe; // egy üres szótár a nevek sorszámának visszakereséséhez.

	for (size_t i = 0; i < tanulok.size(); i++)  // gyorsan fel is töltjük a tanulók alapján
	{
		indexe[tanulok[i].nev] = i;
	}
	// és innentől kezdve csak minden függvénynek oda kell adni.



	cout << tanulok.size();
	cout << tanulok[5].nev;

	cout << kapcsolatok.size();
	
	cout << "1. feladat: Vagd Alma és Parady Csoma barátok-e?\n";

	cout << baratok_e("Vagd Alma", "Parady Csoma", kapcsolatok, indexe) << "\n";

	cout << "Szüre Tibor buliba hívja a barátait, méghozzá úgy, hogy ők is hívják meg minden barátukat, és így tovább. Hányan lesznek végülis a buliban?\n";

	cout << megszamol("Szure Tibor", kapcsolatok, indexe) << "\n";



}