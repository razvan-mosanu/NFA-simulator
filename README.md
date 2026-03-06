# Documentație Proiect: Simulator pentru Automat Finit Nedeterminist (NFA)

## 1. Introducere Teoretică
Un **Automat Finit Nedeterminist (NFA)** este un model matematic abstract utilizat în teoria limbajelor formale pentru a recunoaște șabloane și a accepta limbaje regulate. Spre deosebire de un Automat Finit Determinist (DFA), un NFA permite existența mai multor tranziții posibile pentru aceeași stare și același simbol citit, precum și posibilitatea de a nu avea nicio tranziție definită (blocaj).

Din punct de vedere formal, un NFA este definit ca un cvintuplu:
$$M = (Q, \Sigma, \delta, q_0, F)$$

Unde:
* $Q$ reprezintă o mulțime finită de stări.
* $\Sigma$ reprezintă alfabetul de intrare (o mulțime finită de simboluri).
* $\delta : Q \times \Sigma \rightarrow \mathcal{P}(Q)$ este funcția de tranziție, care asociază unei stări și unui simbol o **submulțime** de stări posibile.
* $q_0 \in Q$ este starea inițială.
* $F \subseteq Q$ este mulțimea stărilor finale (de acceptare).

Un cuvânt este acceptat de NFA dacă **există cel puțin un drum** valid de la starea inițială către o stare finală, consumând integral simbolurile cuvântului.

---

## 2. Structura și Formatul Fișierului de Intrare
Pentru ca simulatorul să poată instanția corect automatul, datele trebuie furnizate printr-un fișier text (ex: `NFA.in`), respectând cu strictețe următoarea ordine a elementelor:

1. **Linia 1 - Mulțimea stărilor ($Q$):** Toate stările automatului, separate prin spațiu (ex: `q0 q1 q2`). Prefixul `q` este utilizat convențional.
2. **Linia 2 - Stările finale ($F$):** Stările de acceptare, separate prin spațiu.
3. **Linia 3 - Starea inițială ($q_0$):** Starea de la care începe procesarea.
4. **Linia 4 - Alfabetul ($\Sigma$):** Simbolurile acceptate de automat. Programul suportă și **simboluri compuse** (ex: `ab`), nu doar caractere individuale.
5. **Linia 5 - Cuvintele de testat:** Lista de cuvinte ce urmează a fi verificate. Simbolul `!` este rezervat și semnifică **cuvântul vid** ($\lambda$ sau $\epsilon$).
6. **Liniile 6+ - Funcția de tranziție ($\delta$):** Fiecare linie definește o tranziție în formatul: `[Stare_Sursă] [Stare_Destinație] [Simbol]`. 

### Exemplu de Input Valid (`NFA.in`):
```text
q0 q1 q2 q3
q1 q3
q0
a b ab
! a ab b abb aa
q0 q0 a
q0 q1 ab
q0 q2 a
q2 q3 b
q1 q1 b
```

---

## 3. Detalii de Implementare și Arhitectură
Proiectul este implementat în limbajul **C++**, respectând paradigma Programării Orientate pe Obiecte (OOP) prin încapsularea logicii în clasa `NFA`.

### 3.1. Structuri de Date Utilizate
* `std::unordered_map<std::string, int> fr`: Realizează maparea eficientă ($O(1)$) a numelor stărilor sub formă de șiruri de caractere (ex: "q0") în indici numerici, facilitând accesul rapid la liste de adiacență.
* `std::vector<std::vector<std::pair<int, std::string>>> L`: Reprezintă graful automatului sub forma unei liste de adiacență, unde indexul este starea sursă, iar elementele stochează destinația și simbolul tranziției.
* `std::set<int> stari_curente`: **Nucleul logicii nedeterministe.** La fiecare pas, automatul reține un set de stări în care se poate afla simultan. Utilizarea structurii de tip `set` previne duplicarea stărilor în cazul în care mai multe drumuri converg în același punct.

### 3.2. Logica de Procesare (Nedeterminismul)
Funcția de evaluare simulează paralelizarea teoretică a unui NFA astfel:
1. Inițializează setul de stări curente cu starea inițială $q_0$.
2. Pentru fiecare simbol extras din cuvânt, calculează reuniunea tuturor stărilor destinație accesibile din *fiecare* stare prezentă în setul curent.
3. Setul curent este suprascris de noul set de destinații. Dacă noul set este gol, drumul se consideră blocat.
4. La finalul cuvântului, automatul verifică dacă intersecția dintre setul stărilor curente și mulțimea stărilor finale $F$ este nevidă. Dacă da, cuvântul este **acceptat**.

### 3.3. Managementul Simbolurilor Compuse (Greedy Matching)
Deoarece alfabetul poate conține simboluri formate din mai multe caractere (ex: `ab`), extragerea simbolurilor din cuvânt se face prin metoda `CelMaiLungSimbol`. Aceasta aplică o abordare de tip *greedy*, căutând în alfabet cea mai lungă secvență de caractere care se potrivește cu prefixul curent al cuvântului rămas de procesat.

---

## 4. Mod de Utilizare
Pentru a rula simulatorul:
1. Asigurați-vă că structura de directoare și căile absolute/relative către fișierele de I/O din funcția `main` sunt configurate corect pentru mediul local.
2. Populați fișierul de intrare respectând cu strictețe formatul descris în secțiunea 2.
3. Compilați și executați programul. 
4. Rezultatele vor fi generate în fișierul de ieșire configurat, detaliind pas cu pas traseul automatului pentru fiecare cuvânt evaluat (stările active, simbolul citit, eventualele blocaje și rezultatul final: `true` sau `false`).