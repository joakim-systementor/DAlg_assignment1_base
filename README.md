# Startkod till IoT-gateway med ringbuffert

Projektet innehåller en simulator, demonstrationskod och automatiserade tester. Ändra endast kod som är markerad med `TODO`.

## Skapa ett eget repository

Skapa ett eget fristående repository från kursens repository innan du börjar arbeta. Använd inte knappen `Fork`, eftersom en fork fortsätter att vara kopplad till det ursprungliga repositoryt.

### Rekommenderad metod

1. Öppna mallrepositoryt [joakim-systementor/DAlg_assignment1_base](https://github.com/joakim-systementor/DAlg_assignment1_base) på GitHub
1. Klicka på `Use this template`
1. Välj `Create a new repository`
1. Välj ditt eget GitHub-konto som ägare
1. Ange ett namn för ditt repository
1. Välj `Private` som synlighet
1. Klicka på `Create repository`
1. Bjud in GitHub-kontot `joakim-systementor` enligt instruktionen nedan
1. Klona ditt nya repository, inte kursens ursprungliga repository

```powershell
git clone <webbadress-till-ditt-nya-repository>
cd <namnet-på-ditt-nya-repository>
```

Repositoryt som skapas med `Use this template` är fristående. När du pushar kod eller skapar pull requests påverkar det därför inte kursens ursprungliga repository.

### Bjud in läraren

Repositoryt ska vara privat och GitHub-kontot `joakim-systementor` ska ha åtkomst till det.

1. Öppna ditt nya repository på GitHub
1. Klicka på `Settings`
1. Välj `Collaborators` under `Access`
1. Klicka på `Add people`
1. Sök efter och välj `joakim-systementor`
1. Bekräfta inbjudan

Kontrollera att inbjudan visas under repositoryts collaborators. Det räcker inte att endast skicka repositoryts webbadress eftersom läraren inte kan öppna ett privat repository utan åtkomst.

### Om `Use this template` saknas

1. Ladda ned kursens repository med `Code` och `Download ZIP`
1. Packa upp filerna i en ny mapp
1. Skapa ett nytt tomt och privat repository på ditt GitHub-konto utan README, `.gitignore` eller licens
1. Öppna en terminal i den uppackade mappen
1. Kör kommandona nedan och ersätt platshållarna med dina egna uppgifter

```powershell
git init
git add .
git commit -m "Initial version"
git branch -M main
git remote add origin https://github.com/<ditt-konto>/<ditt-repository>.git
git push -u origin main
```

Bjud därefter in `joakim-systementor` enligt instruktionen ovan.

## Filer som ska ändras

* `src/ring_buffer.cpp`

För underlag till Väl godkänt finns frivilliga, tydligt markerade `TODO`-områden i `include/ring_buffer.h` och `src/ring_buffer.cpp`. Genomför högst en av de angivna förbättringarna.

## Targets i Makefilen

* `make all` bygger demonstrationsprogrammet `gateway.exe`
* `make run` bygger vid behov och kör demonstrationsprogrammet
* `make test` bygger och kör de ordinarie testerna i `tests.exe`
* `make test_vg` bygger och kör testet för den valda VG-förbättringen i `test_vg.exe`
* `make clean` tar bort `gateway.exe`, `tests.exe` och `test_vg.exe`

## Bygg och kör demonstrationen

```powershell
make all
make run
```

## Bygg och kör de ordinarie testerna

```powershell
make test
```

Startkoden går att bygga innan ringbufferten är implementerad, men testerna kommer då att rapportera fel. När alla obligatoriska `TODO`-områden är korrekt implementerade ska samtliga ordinarie tester ge resultatet `GODKÄNT`.

## Bygg och kör VG-testet

Ändra variabeln `VG_TEST_SOURCE` i `Makefile` så att den pekar på testfilen för den förbättring du har valt. Kör därefter:

```powershell
make test_vg
```

## Alternativ policy

Om du vill testa dig själv får du implementera en alternativ policy för vad som händer när bufferten är full. Då ansvarar du själv för att implementera de nödvändiga ändringarna och anpassa testerna så att de stämmer med den valda policyn. Detta påverkar **inte** betyget.
