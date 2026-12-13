# Tema: Podul cu greutate limitată

## Parametrii variantei
- Greutatea maximă admisă pe pod ($W$): 4 tone
- Numărul maxim de mașini din sens opus care pot intra înaintea unei mașini care așteaptă ($K$): 3
- Numărul maxim de mașini din același sens care pot depăși o mașină care așteaptă ($P$): $1$
- Mecanisme de sincronizare utilizate: exclusiv semafoare (`sem_t` pe Linux și `HANDLE` / `CreateSemaphore` pe Windows).

---

## Respectarea regulilor f) și g)

- Regula f) — limitarea trecerilor din sens opus ($K = 3$):
	De fiecare dată când o mașină este admisă pe pod (în metoda `admit`), se parcurge lista `queue` a mașinilor aflate în așteptare și se incrementează contorul `opp_turns` pentru toate mașinile care așteaptă din sens opus. Înainte ca o mașină nouă sau aflată în așteptare să primească permisiunea de intrare (`can_enter`), se verifică toate mașinile aflate înaintea ei în `queue`. Dacă există cel puțin o mașină din sens opus al cărei contor `opp_turns` a ajuns la $K$, accesul este blocat. Astfel, din momentul în care o mașină cere accesul, pot intra înaintea ei cel mult $K$ mașini din sens opus.
- Regula g) — limitarea depășirilor din același sens ($P = 1$):
	Atunci când o mașină este admisă pe pod (`admit`), pentru fiecare mașină din același sens care a cerut accesul înaintea ei (aflată înaintea sa în `queue`), se incrementează contorul `overtakes`. La evaluarea intrării (`can_enter`), dacă înaintea mașinii curente în `queue` există o mașină din același sens care a fost deja depășită de $P$ ori (`overtakes >= P`), mașina curentă nu poate intra. În acest mod, o mașină grea nu poate fi depășită la nesfârșit de mașini mai ușoare venite ulterior.

Prevenirea interblocajului (deadlock):
Verificarea condițiilor din `can_enter` se oprește în momentul în care se ajunge la mașina evaluată. Prin urmare, o mașină poate fi blocată doar de mașini care au cerut accesul înaintea ei, iar prima mașină din `queue` nu este niciodată restricționată de regulile f) și g), garantând progresul continuu al traficului.

---

## De ce regulile f) și g) nu contrazic regula e)

Regula e) prevede că o mașină nu are voie să fie ținută pe loc fără motiv: dacă pe pod nu sunt mașini din sens opus, greutatea ei încape și nu așteaptă nicio mașină din sens opus, atunci mașina trebuie să intre.

1. Față de regula f): Dacă nu așteaptă nicio mașină din sens opus în coadă, condiția `w->opp_turns >= K` pentru o mașină din sens opus nu se poate activa niciodată (nu există niciun `Waiter` din sens opus). Deci regula f) nu poate bloca o mașină atunci când nu există trafic care așteaptă din sens opus.
2. Față de regula g): În ipoteza regulii e), nicio mașină din același sens nu este blocată în coadă dacă greutatea ei încape pe pod. O mașină mai ușoară este oprită de regula g) doar atunci când există deja o mașină mai grea din același sens care așteaptă în fața ei și a fost depășită de $P$ ori — situație în care blocarea are un motiv justificat (eliberarea podului pentru a permite intrarea mașinii grele și evitarea înfometării acesteia). Atunci când nicio mașină din același sens nu așteaptă în coadă, contorul `overtakes` nu blochează nicio intrare, iar mașina intră imediat.