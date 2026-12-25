
# Abschlussprojekt_Programmieren2 - Topologieoptimierung

Dieses Projekt führt eine vereinfachte Topologieoptimierung für zweidimensionale Strukturen durch. Die Struktur wird durch Massepunkte und Federn beschrieben. Durch das schrittweise Entfernen von Massepunkten wird die Masse der Struktur reduziert, während eine möglichst hohe Steifigkeit erhalten bleiben soll, somit ist die Verformung gering zu halten.

## Projektinhalt

* Erzeugung eines rechteckigen Bauraums
* Definition von Lagern und externen Kräften
* Berechnung der Verschiebungen und Verformungsenergien
* schrittweise Reduktion der Masse
* Überprüfung des Zusammenhangs und der mechanischen Stabilität
* Darstellung der Struktur und ihrer Verformung
* farbliche Darstellung der Energieverteilung
* Vergleich des Optimierungsverfahrens mit einer vollständigen Enumeration

## Projektstruktur

```text
.
├── build/
├── images/
│   ├── initial_model.png
│   ├── optimized_model.png
│   └── deformed_model.png
├── src/
│   ├── main.cpp
│   ├── model.cpp
│   ├── model.hpp
│   ├── solver.cpp
│   ├── solver.hpp
│   ├── connectivity.cpp
│   ├── connectivity.hpp
│   ├── optimizer.cpp
│   ├── optimizer.hpp
│   ├── visualization.cpp
│   ├── visualization.hpp
│   ├── tests.cpp
│   └── tests.hpp
├── thirdparty/
│   ├── eigen-5.0.1/
│   └── MCIGraph_lib/
├── .clang-format
├── .gitignore
├── Makefile
└── README.md
```

## Installation

Das Projekt wurde in Windows entwickelt und getestet.

### Git installieren

Git for Windows von https://git-scm.com/download/win herunterladen und installieren. Die Standardeinstellungen der Installation können übernommen werden.

### Compiler und Make installieren

w64devkit von https://github.com/skeeto/w64devkit/releases herunterladen (x86_64-Version).

Das Archiv vollständig entpacken, beispielsweise nach:

```text
C:\w64devkit
```

Damit der Compiler und Make über das Terminal aufgerufen werden können, muss der Ordner `bin` zur PATH-Umgebungsvariable hinzugefügt werden:

1. Im Windows-Startmenü nach `Umgebungsvariablen` suchen und die Umgebungsvariablen für das eigene Konto öffnen.
2. Unter den Benutzervariablen `Path` auswählen und auf `Bearbeiten` klicken.
3. Über `Neu` den Pfad `C:\w64devkit\bin` hinzufügen (ggf. an den eigenen Installationspfad anpassen).
4. Alle Dialoge mit `OK` schließen und Visual Studio Code bzw. das Terminal neu starten.

Anschließend kann die Installation im Terminal (PowerShell) überprüft werden:

```powershell
git --version
g++ --version
make --version
```

Alle drei Befehle müssen eine Versionsnummer ausgeben.

### Repository klonen

Zuerst muss ein lokaler Projektordner angelegt und in Visual Studio Code über `File > Open Folder` geöffnet werden.

Anschließend wird über `Terminal > New Terminal` ein Terminal geöffnet und das Repository lokal geklont:

```bash
git clone https://github.com/ilimartic/Abschlussprojekt_Programmieren2.git
cd Abschlussprojekt_Programmieren2
```

Die benötigten Bibliotheken Eigen und MCIGraph einschließlich Raylib befinden sich bereits im Ordner `thirdparty/` und müssen nicht separat installiert werden.

## Ausführung

Das Programm wird aus dem Hauptordner des Projekts kompiliert:

```bash
make
```

Anschließend wird das Programm gestartet:

```bash
make run
```

Die ausführbare Datei befindet sich im Ordner `build/`.

Bei der aktuellen Ausführung werden zunächst die Tests und der MBB-Benchmark durchgeführt. Anschließend wird die Struktur in einem Grafikfenster dargestellt.

Die Warnung über den fehlenden `tiles`-Ordner kann ignoriert werden, da für dieses Projekt keine Tiles benötigt werden.

## Mechanisches Modell

Die Struktur besteht aus einem regelmäßigen Raster von Massepunkten, welche durch horizontale, vertikale und diagonale Federn miteinander verbunden sind.

Verwendete Modellparameter:

```text
Masse je Massepunkt: 1 kg
Rasterabstand: 1 m
Federsteifigkeit horizontal und vertikal: 1 N/m
Federsteifigkeit diagonal: 1/sqrt(2) N/m
```

Die Breite und Höhe des Modells geben die Anzahl der Massepunkte an. Ein Modell mit 31 x 8 Massepunkten besitzt somit eine geometrische Abmessung von 30 x 7 m.

Die Federn besitzen keine zusätzliche Masse.

Bei der Optimierung werden Massepunkte nicht aus dem Vektor gelöscht, sondern deaktiviert. Dadurch bleiben die Indizes der Massepunkte und die Zuordnung der Federn erhalten. Federn mit inaktiven Endpunkten werden bei der Berechnung und Darstellung nicht mehr berücksichtigt.

## Berechnungen

### Verschiebungen und Verformungsenergien

Die Berechnung der Steifigkeitsmatrizen und Verformungsenergien erfolgt entsprechend den mathematischen Grundlagen der Aufgabenstellung.

Aus den lokalen Steifigkeitsmatrizen der einzelnen Federn wird die globale Steifigkeitsmatrix aufgebaut. Nach Berücksichtigung der Randbedingungen werden die Verschiebungen mithilfe der LDLT-Zerlegung von `Eigen` berechnet.

Die Energie einer Feder wird jeweils zur Hälfte den beiden verbundenen Massepunkten zugeordnet.

### Nachgiebigkeit und relative Steifigkeit

Zur quantitativen Bewertung der Optimierung wird zusätzlich die Nachgiebigkeit (Compliance) berechnet:

$$
C = F^T U = 2 E_{ges}
$$

Bei gleicher Belastung entspricht eine geringere Nachgiebigkeit einer höheren Steifigkeit.

Die verbleibende relative Steifigkeit wird folgendermaßen berechnet:

$$
s_{rel} = \frac{C_{initial}}{C_{final}} \cdot 100\%
$$

Die relative Steifigkeit bezieht sich dabei ausschließlich auf den verwendeten Lastfall.

## Topologieoptimierung

Für die Optimierung wird ein Greedy-Verfahren verwendet. Pro Iteration wird ein Massepunkt entfernt.

Die entfernbaren Massepunkte werden nach aufsteigender Energie sortiert. Anschließend wird der Massepunkt mit der geringsten Energie probeweise deaktiviert und die verbleibende Struktur überprüft.

Ist die Struktur nicht mehr zusammenhängend oder mechanisch instabil, wird die Entfernung rückgängig gemacht und der nächste Massepunkt überprüft.

Massepunkte mit Lagern oder externen Kräften werden nicht entfernt.

Die Optimierung endet, sobald die Zielmasse erreicht bzw. unterschritten wurde oder kein weiterer Massepunkt entfernt werden kann.

### Zusammenhang und mechanische Stabilität

Der Zusammenhang der Struktur wird mithilfe einer Breitensuche (Breadth-First Search) überprüft.

Da eine zusammenhängende Struktur nicht zwangsläufig mechanisch stabil ist, wird zusätzlich die globale Steifigkeitsmatrix nach Berücksichtigung der Randbedingungen überprüft.

Hierfür wird die LDLT-Zerlegung verwendet. Die Zerlegung muss erfolgreich sein und die Matrix muss positiv sein. Zusätzlich müssen die Diagonaleinträge der D-Matrix größer als `1e-8` sein, um numerisch nahezu singuläre Strukturen auszuschließen.

## Visualisierung

Die Massepunkte, Federn, Lager und externen Kräfte werden mithilfe von MCIGraph dargestellt.

Für die Darstellung der Verformung wird der Parameter `deformation_scale` verwendet:

* `0`: unverformte Struktur
* `1`: berechnete Verformung
* zwischen `0` und `1`: reduzierte Darstellung der Verformung
* größer als `1`: überhöhte Darstellung der Verformung

Die Skalierung beeinflusst ausschließlich die Darstellung und nicht die mechanische Berechnung. Aufgrund der geringen Federsteifigkeiten empfiehlt sich bei großen Verschiebungen ein kleiner Skalierungsfaktor (z. B. `0.01` beim MBB-Benchmark).

Der Parameter `scale` dient zur Umrechnung der Modellkoordinaten von Metern in Pixel.

## Tests

Zur Überprüfung der Implementierung wurden folgende Tests erstellt:

* Model Test: Erzeugung der Massepunkte und Federn
* Solver Test: Berechnung der Verschiebungen und Energien
* Connectivity Test: Überprüfung des Strukturzusammenhangs
* Stability Test: Überprüfung der mechanischen Stabilität

Alle vier Tests wurden erfolgreich ausgeführt.

### Validierung des Solvers

Für die Überprüfung des Solvers wird ein Modell mit 2 x 2 Massepunkten und sechs Federn verwendet.

Verwendete Randbedingungen:

* Festlager an Massepunkt 0
* Loslager in z-Richtung an Massepunkt 1
* Kraft von `10 N` in positiver z-Richtung an Massepunkt 3

Die Referenzwerte der Verschiebungen und Energien wurden durch Lösen des mechanischen Gleichungssystems bestimmt.

Durch die vorgegebenen Lager entfallen drei Freiheitsgrade:

$$
u_{x,0} = u_{z,0} = u_{z,1} = 0
$$

Mit der Abkürzung $a = \frac{1}{2\sqrt{2}}$ ergibt sich das reduzierte Gleichungssystem:

$$
\begin{pmatrix}
1+a & -a & a & 0 & 0\\
-a & 1+a & -a & -1 & 0\\
a & -a & 1+a & 0 & 0\\
0 & -1 & 0 & 1+a & a\\
0 & 0 & 0 & a & 1+a
\end{pmatrix}
\begin{pmatrix}
u_{x,1}\\
u_{x,2}\\
u_{z,2}\\
u_{x,3}\\
u_{z,3}
\end{pmatrix}
=
\begin{pmatrix}
0\\
0\\
0\\
0\\
10
\end{pmatrix}
$$

Aus den berechneten Verschiebungen werden anschließend die Verformungsenergien der Federn bestimmt und jeweils zur Hälfte den verbundenen Massepunkten zugeordnet.

Daraus ergeben sich folgende Referenzwerte:

| Massepunkt | Verschiebung x [m] | Verschiebung z [m] | Energie [J] |
|---|---:|---:|---:|
| 0 | 0 | 0 | 1.29442 |
| 1 | -1.03553 | 0 | 21.1167 |
| 2 | -5 | -1.03553 | 1.29442 |
| 3 | -6.03553 | 8.96447 | 21.1167 |

Zusätzlich wird das Modell mit deaktiviertem Massepunkt 2 getestet.

Die berechneten Verschiebungen und Energien werden mit einer absoluten Toleranz von `1e-4` mit den Referenzwerten verglichen.

## Erweiterungen

### Heatmap

Die Energie der einzelnen Massepunkte wird farblich dargestellt. Massepunkte mit geringer Energie werden blau, Massepunkte mit hoher Energie rot dargestellt.

Die Energien werden auf die maximale Massepunktenergie des jeweiligen Modellzustands normiert. Dadurch lässt sich das Optimierungskriterium direkt erkennen.

Da die Normierung für jeden Modellzustand separat erfolgt, können die Farben verschiedener Modellzustände nicht als absolute Energiewerte miteinander verglichen werden.

### Vollständige Enumeration

Zur Überprüfung des Greedy-Verfahrens wurde zusätzlich eine vollständige Enumeration für ein kleines Modell implementiert.

Dabei werden alle möglichen Kombinationen entfernbarer Massepunkte untersucht und die Nachgiebigkeit der zusammenhängenden und mechanisch stabilen Strukturen miteinander verglichen.

Verwendetes Testmodell:

```text
Raster: 5 x 3 Massepunkte
Festlager: (0, 2)
Loslager in z-Richtung: (4, 2)
Kraft: 10 N in z-Richtung an (2, 0)
Initiale Masse: 15 kg
Zielmasse: 10 kg
```

Da die beiden Lagerpunkte und der Kraftangriffspunkt nicht entfernt werden dürfen, ergeben sich für die Entfernung von fünf Massepunkten aus zwölf möglichen Kandidaten:

$$
\binom{12}{5} = 792
$$

| Kennwert | Ergebnis |
|---|---:|
| Untersuchte Kombinationen | 792 |
| Zulässige Kombinationen | 27 |
| Initiale Nachgiebigkeit [J] | 186.998 |
| Beste Nachgiebigkeit der Enumeration [J] | 312.763 |
| Nachgiebigkeit des Greedy-Verfahrens [J] | 312.763 |
| Abweichung vom Optimum [%] | ca. 0 |
| Verbleibende relative Steifigkeit [%] | 59.79 |

Das Greedy-Verfahren erreicht für dieses Testmodell das globale diskrete Optimum.

Da die Anzahl der möglichen Kombinationen mit zunehmender Modellgröße stark wächst, eignet sich die vollständige Enumeration nur für kleine Modelle. Für größere Modelle kann nicht garantiert werden, dass das Greedy-Verfahren das globale Optimum erreicht.

## MBB-Benchmark

Zur Überprüfung der Topologieoptimierung wurde der MBB-Balken aus der Aufgabenstellung nachgebildet.

Verwendete Modellparameter:

```text
Raster: 31 x 8 Massepunkte
Loslager in z-Richtung: (0, 7)
Festlager: (30, 7)
Kraft: 1 N in z-Richtung an (15, 0)
Zielmasse: 50 % der initialen Masse
```

Die Modellgröße wurde entsprechend der länglichen Geometrie des MBB-Balkens gewählt. Aufgrund der geringen Federsteifigkeiten wurde eine Kraft von `1 N` verwendet.

### Ergebnisse

| Kennwert | Initiales Modell | Optimiertes Modell |
|---|---:|---:|
| Masse [kg] | 248 | 124 |
| Nachgiebigkeit [J] | 13.3542 | 62.8374 |
| Relative Steifigkeit [%] | 100 | 21.2521 |

Die Masse wurde um 50 % reduziert. Dabei verbleiben ca. 21.25 % der ursprünglichen lastfallbezogenen Steifigkeit.

Die optimierte Struktur ist weiterhin zusammenhängend und mechanisch stabil.

### Darstellung der Ergebnisse

Initiales Modell:

![Initiales Modell](images/initial_model.png)

Optimiertes Modell:

![Optimiertes Modell](images/optimized_model.png)

Optimiertes Modell mit Verformung:

![Optimiertes Modell mit Verformung](images/deformed_model.png)

Für die Darstellung der Verformung wurde ein Skalierungsfaktor von `0.01` verwendet, da aufgrund der geringen Federsteifigkeiten große Verschiebungen entstehen.

Trotz der symmetrischen Ausgangsgeometrie und Belastung entsteht keine vollständig symmetrische Struktur, da das Greedy-Verfahren einzelne Massepunkte nacheinander entfernt und keine Symmetrie vorgibt.

## Grenzen des Modells

Die Berechnung basiert auf einem linearen Federmodell. Änderungen der Federrichtungen durch die Verformung werden nicht berücksichtigt.

Aufgrund der geringen Federsteifigkeiten können große Verschiebungen entstehen, die außerhalb des physikalischen Gültigkeitsbereichs des linearisierten Modells liegen.

## Verwendete Bibliotheken und Quellen

* Aufgabenstellung und bereitgestellter Beispielcode der Lehrveranstaltung Programmieren II
* [Eigen 5.0.1](https://eigen.tuxfamily.org/): Matrizenberechnungen und Lösung des Gleichungssystems
* MCIGraph: grafische Darstellung
* [Raylib 5.0](https://www.raylib.com/): Grundlage von MCIGraph
* [w64devkit](https://github.com/skeeto/w64devkit): Compiler- und Build-Umgebung
* [Clang-Format](https://clang.llvm.org/docs/ClangFormat.html): einheitliche Formatierung des Quellcodes anhand der `.clang-format`-Konfigurationsdatei