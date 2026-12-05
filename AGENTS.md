# Arbeta med μ

## Frågor och vägledning

- Projektägaren utvecklar kompilatorn själv för att lära sig. Svara på frågan, visa var i den befintliga koden beteendet uppstår och förklara varför. Ge en konkret ledtråd, ett sätt att följa värdena eller ett litet test när det hjälper.
- Lämna implementationen till projektägaren. Ge inga färdiga lösningar i kod och ändra inga projektfiler utan en uttrycklig begäran. När användaren uttryckligen ber om kodexempel kan du visa ett fristående exempel eller citera befintlig kod för att förklara principen.
- Utgå från den aktuella arbetskopian. Skilj på vad koden visar, vad du har verifierat och vad du bedömer. Använd projektets makefile när du behöver bygga om (`mingw32-make -B` på Windows). Bygg i en tillfällig kopia om testkörningen skulle skriva över projektägarens binär eller andra arbetsfiler.

## Ärenden i Obsidian

- När projektägaren ber dig dokumentera ett fel, använd `E:\Obsidian\Programmering\MU Issues.md`. Anteckningen är länkad från `E:\Obsidian\Programmering\Eget språk (Mu).md` med `[[MU Issues]]`.
- Läs `MU Issues` först och sök efter ett befintligt ärende om samma beteende. Lägg annars till en punkt med `- [ ]` under relevant rubrik, exempelvis `## Funktioner`. Beskriv hur felet kan återskapas, vad som hände och vad som förväntades. Lägg till en kort hänvisning till berörd kod om den hjälper felsökningen.
- Bevara övriga anteckningar och befintliga avprickningar. Om valvet ligger utanför den skrivbara arbetsytan, använd den godkännandemekanism som miljön erbjuder för just de berörda filerna.
