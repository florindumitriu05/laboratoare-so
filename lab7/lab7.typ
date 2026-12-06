#set page(paper: "a4", numbering: "1", margin: 4em)
#show heading: set block(below: 2em)

#import "@preview/codly:2.0.0" as codly
#import "@preview/codly-languages:0.1.8": codly-languages
#show: codly.lang-set_(languages: codly-languages)
#show raw.where(block: true): codly.new

#show title: set align(center)
#show title: set block(below: 3em)
#title()[
  Sisteme de operare \
  Laborator 7
]

#link("https://github.com/florindumitriu05/laboratoare-so/tree/main/lab7")

= Logica
Cand un fir de culoarea `c` incearca sa acceseze resursa acesat verifica daca:
- exista fire de culoarea opusa care sunt active $->$ asteapta
- nu exista fire de culoarea opusa care asteapta $->$ poate accesa resursa
- este randul culorii `c` si `entry_count` (numarul de fire de culoarea `c` care au accesat resursa) este sub pragul `MAX_BATCH` $->$ poate accesa resursa
- altfel $->$ asteapta
\
La eliberarea resursei ultimul fir (`active[c] == 0`) reseteaza `entry_count` la 0 si seteaza randul:
- daca exista fire de culoarea opusa care asteapta $->$ `turn = opp`
- altfel, daca exista fire de aceiasi culoare care asteapta $->$ `turn = c`
- altfel, randul ramane neschimbat

#pagebreak()
= Linux
#image("images/linux-run.png")
Am folosit:
- `pthread_create` si `pthread_join` pentru a crea si astepta fire de executie
- `pthread_mutex_t` si `pthread_cond_t` pentru a organiza accesarea resursei comune

= Windows
#image("images/windows-run.png")
Am folosit:
- `CreateThread`, `WaitForMultipleObjects` si `CloseHandle` pentru a crea, astepta si opri firele de executie
- `CRITICAL_SECTION` si `CONDITION_VARIABLE` pentru a organiza accesarea resursei comune
