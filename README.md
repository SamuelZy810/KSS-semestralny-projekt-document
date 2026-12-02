# Smerovacie protokoly v sieťach VANET

Semestrálna práca na predmet Komunikačné služby a siete (FIIT STU, 2026/27).

- `main.tex` zostavuje dokument a bibliografiu; `cover.tex` obsahuje titulný list.
- `sections/` obsahuje kapitoly; `references.bib` obsahuje citované zdroje.
- `simulations/vanet-routing.cc` je zjednodušený scenár ns-3 pre AODV a DSR; `tests/test_vanet_results.py` overuje jeho výstup.

## Zostavenie PDF

V Overleafe nahrajte súbory vrátane priečinka `sections/`, nastavte `main.tex` ako hlavný súbor a zvoľte LuaLaTeX. Na lokálne zostavenie potrebujete LuaLaTeX, BibTeX, balíky `newtx` a `fontaxes` a slovenskú jazykovú podporu balíka `babel`. V koreňovom priečinku spustite:

~~~sh
lualatex -interaction=nonstopmode -halt-on-error main.tex
bibtex main
lualatex -interaction=nonstopmode -halt-on-error main.tex
lualatex -interaction=nonstopmode -halt-on-error main.tex
~~~

Výsledný dokument je `main.pdf`.

## Zjednodušený experiment ns-3

Použite **ns-3.49** (vydané 7. októbra 2026), zdrojový archív `ns-3.49.tar.bz2` je na stránke <https://www.nsnam.org/releases/ns-3-49/>. Simulácie boli spustené na systéme Proxmox VE, ktorý je založený na Debiane 13 (Trixie), s jadrom Linux `7.0.2-6-pve`. Postup je určený pre nový projekt na Debiane 13 Trixie alebo systéme z neho odvodenom. ns-3.49 vyžaduje g++ 11.1 alebo novší, Python 3.10 alebo novší a CMake 3.25 alebo novší; verzie v Debiane 13 tieto požiadavky spĺňajú. Rozbaľte archív a nastavte `NS3_HOME` na jeho koreň; skript `ns3` musí byť v tomto adresári. Základné nástroje nainštalujete pomocou `sudo apt-get install g++ python3 cmake ninja-build`.

~~~sh
(cd "$HOME" && wget https://www.nsnam.org/releases/ns-3.49.tar.bz2 && tar xjf ns-3.49.tar.bz2)
export NS3_HOME="$HOME/ns-3.49"   # upravte podľa umiestnenia rozbaleného archívu
cp simulations/vanet-routing.cc "$NS3_HOME/scratch/vanet-routing.cc"
(cd "$NS3_HOME" && ./ns3 configure --enable-modules=aodv,applications,core,dsr,internet,mobility,network,wifi && ./ns3 build -j 4)
(cd "$NS3_HOME" && ./ns3 run --no-build 'scratch/vanet-routing --protocol=AODV --nodes=20 --seed=7')
(cd "$NS3_HOME" && ./ns3 run --no-build 'scratch/vanet-routing --protocol=DSR --nodes=20 --seed=7')
(cd "$NS3_HOME" && ./ns3 run --no-build 'scratch/vanet-routing --protocol=AODV --nodes=60 --seed=7')
(cd "$NS3_HOME" && ./ns3 run --no-build 'scratch/vanet-routing --protocol=DSR --nodes=60 --seed=7')
NS3_HOME="$NS3_HOME" python3 -m unittest discover -s tests -v
~~~

Každý beh vypíše jeden CSV riadok bez hlavičky, v poradí `protocol,nodes,seed,tx,rx,pdr,mean_delay_ms`. `pdr = rx/tx`; pri `rx=0` je oneskorenie `NA`. Uzly 0 a 1 sú nehybné koncové body na 400 m úseku; ostatné uzly sa pohybujú 3 m/s po štyroch rovnobežných priamych cestách. Zdroj odošle 20 paketov s 128-bajtovým UDP obsahom od 10. do 29. sekundy; simulácia končí v 35. sekunde. Scenár neimplementuje GPSR ani realistickú cestnú premávku. Získané hodnoty samy osebe nestačia na všeobecný záver o VANET v meste; dokument zatiaľ neuvádza namerané výsledky.
