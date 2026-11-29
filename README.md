# Smerovacie protokoly v sieťach VANET

Semestrálna práca na predmet Komunikačné služby a siete (FIIT STU, 2026/27).

- `main.tex` zostavuje dokument, obsah a zoznam literatúry.
- `cover.tex` obsahuje údaje a rozloženie titulného listu.
- `sections/` obsahuje zdrojové súbory jednotlivých kapitol.
- `references.bib` obsahuje zdroje zo špecifikácie. Literatúra sa čísluje podľa poradia citovania v texte.

## Zostavenie PDF

V Overleafe nahrajte súbory vrátane priečinka `sections/`, nastavte `main.tex` ako hlavný súbor a zvoľte pdfLaTeX. Na lokálne zostavenie potrebujete pdfLaTeX, BibTeX, balíky `newtx` a `fontaxes` a slovenskú jazykovú podporu balíka `babel`.

V koreňovom priečinku projektu spustite:

~~~sh
pdflatex -interaction=nonstopmode -halt-on-error main.tex
bibtex main
pdflatex -interaction=nonstopmode -halt-on-error main.tex
pdflatex -interaction=nonstopmode -halt-on-error main.tex
~~~

Výsledný dokument je `main.pdf`.
