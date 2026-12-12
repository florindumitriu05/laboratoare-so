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
  Laborator 8
]

#link("https://github.com/florindumitriu05/laboratoare-so/tree/main/lab7")

= O primă versiune, fără protecție la înfometare
- exemplu în care o mașină așteaptă din cauza mașinilor din sens opus
  #raw(read("assets/main_caz_1a.cpp"), lang: "cpp", block: true)
  #raw(read("assets/rulare_caz_1a.txt"))

- exemplu în care o mașină grea este depășită în mod repetat de mașini ușoare din același sens.

  #raw(read("assets/main_caz_1b.cpp"), lang: "cpp", block: true)
  #raw(read("assets/rulare_caz_1b.txt"))