# Änderungsprotokoll

Die Einträge stammen aus der Commit-Historie der Programme. Die neueste Version steht jeweils oben.
Für Versionen vor dem ersten Eintrag gibt es keine Aufzeichnungen. Bei einer Angabe wie `5.6.0-3`
ist die letzte Zahl die Paketversion: Das Programm bleibt gleich, nur das Paket ist neu.

## AV1-Converter

### 1.4.1 (17.12.2026)
- Das Lauf-Protokoll wird gesammelt geschrieben statt nach jeder Zeile: spätestens nach 15 s,
  beim Beenden und bei einem Absturz. Das spart Schreibzugriffe bei langen Läufen.
- Ergebnisse, die noch an den Platz des Originals kommen, werden gesammelt mit einem `fsync`
  gesichert.
- Die Oberfläche speichert ihre Einstellungen erst 2 s nach der letzten Änderung und nur, wenn sich
  etwas geändert hat.
- Lizenz GPL-3.0-or-later.

### 1.4.0-2 (31.10.2026)
- Neue Versionen werden automatisch gebaut und kommen über die Paketquelle.

### 1.4.0 (17.10.2026)
- Erster Eintrag: Videos eines Ordners samt Unterordnern nach AV1 umwandeln, mit den Einstellungen
  des HandBrake-Profils „AV1 MKV 2160p60 4K“.
- Kodieren per CPU (HandBrake) oder GPU (ffmpeg mit VAAPI).
- HDR-Angaben per `mkvpropedit` im MKV-Container.
- Grafische Oberfläche (GTK 3) und Terminal-Version.

## Intro-Cutter

### 5.6.1 (31.10.2026)
- Das Vorschaubild entsteht in einer sicher angelegten Temp-Datei statt unter einem vorhersagbaren
  Namen in `/tmp`.

### 5.6.0-3 (31.10.2026)
- Text im Über-Dialog geändert.
- Lizenz GPL-3.0-or-later.

### 5.6.0-2 (31.10.2026)
- Neue Versionen werden automatisch gebaut und kommen über die Paketquelle.
- Dieses Paket wurde zurückgezogen und durch 5.6.0-3 ersetzt.

### 5.6.0 (17.10.2026)
- Erster Eintrag: Intro am Anfang, Outro am Ende oder automatische Erkennung ohne Referenz-Video,
  auch für mehrere verschiedene Intros, mit bildgenauem Schnitt je Video. Im Zweifel wird nicht
  geschnitten.
- Schnitt per Copy, CPU, GPU (VAAPI) oder GPU + CPU parallel.
- Intro-Ende bildgenau am Video festlegen, Restdauer der Bearbeitung, Hash-Cache ansehen und
  aufräumen.
- Grafische Oberfläche (GTK 3), Terminal-Version und Debian-Paket.

## Duplikat-Finder

### 1.0.7 (29.12.2026)
- Ein Paket für Linux Mint 22 und 27 (Ubuntu 24.04 und 26.04): Ein zweiter Hilfsprozess für FFmpeg 8
  liegt bei, das Programm nimmt von selbst den passenden.

### 1.0.6 (29.12.2026)
- JPEG-Bilder sind wieder lesbar. Vorher galt jedes als nicht dekodierbar und tauchte in keiner Gruppe auf.
- Byte-identische Dateien werden vor dem Lesen erkannt. Von jedem Inhalt wird nur eine Datei gelesen,
  Kopien bilden auch dann eine Gruppe, wenn sie sich nicht dekodieren lassen.

### 1.0.5 (06.12.2026)
- Die Fenstergröße lässt sich wieder frei ziehen. Nach dem Maximieren auf einem breiten Bildschirm
  war das Fenster vorher nicht mehr kleiner zu bekommen.
- Die Werkzeugleiste der Ergebnisseite bricht bei schmalem Fenster in zwei Zeilen um.

### 1.0.4 (31.10.2026)
- Lizenz GPL-3.0-or-later.
- Ist „Symbolische Links nicht verfolgen“ aus, erscheint eine verlinkte Datei unter ihrem echten
  Pfad und nicht mehr als Duplikat ihrer selbst.
- Hardlink- und Symlink-Aktionen ersetzen eine Datei nicht mehr, wenn das Ziel fehlt oder auf sie
  selbst zeigt, und lassen keine `.df-link-*`-Datei mehr liegen.

### 1.0.3-2 (31.10.2026)
- Neue Versionen werden automatisch gebaut und kommen über die Paketquelle.

### 1.0.3 (17.10.2026)
- Erster Eintrag: Doppelte Videos und Bilder anhand des Inhalts finden.
- Hilfsprozesse mit CPU und GPU (VAAPI) parallel, Vergleich per pHash, SQLite-Datenbank.
- Teilclips per Chromaprint, Auswahlregeln und Dateiaktionen.
- Grafische Oberfläche (GTK 3), Terminal-Version und Debian-Paket.

## Mediathek Downloader

Bis Version 1.2 hieß das Programm ZDF-Downloader.

### 2.8.3 (06.12.2026)
- Die Vorschau steht beim Start sofort, mit der Liste vom letzten Mal („Stand: …“). Das Programm
  frischt sie im Hintergrund auf und arbeitet die neue Liste ein, ohne Auswahl, offene Titel oder
  die Ansicht zu verlieren; „Vorschau neu laden“ fragt darum nicht mehr nach.
- Die Liste lädt etwa dreimal so schnell: sechs Anfragen gleichzeitig statt nacheinander.
- Solange die alte Liste steht, holt ein Titel beim Öffnen oder Anhaken seine Folgen sofort frisch,
  vor der Auffrischung im Hintergrund. Was es nicht mehr gibt, verschwindet mit einem Hinweis.
- Schont SSDs: Das Protokoll wird gesammelt geschrieben, Einstellungen, Warteschlange und
  Zwischenspeicher nur, wenn sich etwas geändert hat.

### 2.8.2 (12.11.2026)
- Umwandlungen über die Grafikkarte weichen nicht mehr auf den Prozessor aus. Bei manchen Dateien
  scheiterte das Umrechnen in der Grafikkarte kurz vor dem Ende; dann dekodiert jetzt der
  Prozessor, und die Grafikkarte kodiert weiter – genauso schnell.
- Die Lautstärke des Players bleibt über einen Neustart erhalten.

### 2.8.1 (12.11.2026)
- Fehlt der Grafikkarte beim Umwandeln kurz Speicher, versucht das Programm es nach 30 Sekunden
  noch zweimal dort, statt gleich auf den viel langsameren Prozessor auszuweichen.
- Die Rückblick-Erkennung dekodiert die Folgen nacheinander und, solange eine Umwandlung die
  Grafikkarte nutzt, in Software.

### 2.8.0 (12.11.2026)
- Abspann überspringen: Der Player erkennt den Abspann am Ton benachbarter Folgen; der Knopf
  „Abspann überspringen“ (auch → und I) führt zur nächsten Folge.
- Rückblicke überspringen: „Was bisher geschah“ wird an Ton oder Bild aus den vorigen Folgen
  erkannt; Knopf „Rückblick überspringen“ (folgt das Intro direkt, auch darüber) und neue
  Einstellung „Rückblicke automatisch überspringen“. Die vorige Folge muss geladen sein; beim ersten
  Mal dauert die Erkennung je Folge einige Minuten im Hintergrund.

### 2.7.1 (12.11.2026)
- Meldungen oben verschwinden nach 10 Sekunden von selbst.
- Fertige Aufträge verschwinden automatisch aus der Warteschlange; der Knopf „Fertige entfernen“
  entfällt.
- Der Kopf der Warteschlange zeigt, wie viele Aufträge noch auf die Umwandlung warten.

### 2.7.0 (10.11.2026)
- Player-Tasten lassen sich unter Einstellungen → „Tasten im Player“ frei belegen.
- „Intro überspringen“ steht jetzt unten links; → während des Intros springt ans Intro-Ende.
- Der Reiter „Neue Folgen“ entfällt: Die neuen Folgen stehen jetzt oben in „Meine Videos“.
- Der Reiter „Warteschlange“ zeigt, ob die Aufträge laufen, angehalten sind oder warten; die
  ungenaue Restzeit im Kopf der Warteschlange ist weg.
- Statistik: Knopf „Statistik zurücksetzen“ löscht die erfasste Sehzeit.
- Neue Einstellung „Reine Audio-Inhalte ausblenden“: Hörfassungen ohne Bildfassung, Podcasts und
  Radio-Talks.

### 2.6.2 (10.11.2026)
- Windows nutzt jetzt auch die Grafikkarte: Der Player rechnet das Bild mit Direct3D 11 um, die
  AV1-Umwandlung dekodiert das Ausgangsvideo in der Grafikkarte.

### 2.6.1 (10.11.2026)
- Intros werden jetzt auch unter Windows erkannt; bisher fehlte dort der Knopf „Intro überspringen“.

### 2.6.0 (10.11.2026)
- Der Player rechnet das Bild unter Linux in der Grafikkarte um (abschaltbar unter Einstellungen →
  Player) und ruckelt auch bei 1080p mit 50 Bildern je Sekunde nicht mehr.
- Die AV1-Umwandlung dekodiert mit der Grafikkarte auch das Ausgangsvideo, etwa dreimal so schnell.
- Weniger Last im Leerlauf; „Meine Videos“ prüft im Hintergrund, ob die Dateien noch da sind.
- Warteschlange: Serien mit mindestens drei offenen Aufträgen bekommen eine Gruppenzeile zum
  Pausieren, Fortsetzen und Entfernen; ist alles erledigt, meldet das System „Warteschlange fertig“.
- Hörfassungen gelten als Tonspur mit Audiodeskription derselben Folge, nicht als eigene Folge.
- Intros werden gleich nach dem Download gesucht; die Taste I überspringt das Intro.
- Protokoll und Zwischenspeicher wachsen nicht mehr unbegrenzt.

### 2.5.1 (10.11.2026)
- Intros überspringen: Während des Vorspanns erscheint der Knopf „Intro überspringen“; mit
  „Intros automatisch überspringen“ (Einstellungen → Player) springt der Player von selbst weiter.
  Erkannt wird das Intro am Ton benachbarter Folgen derselben Serie.
- Serie löschen bricht auch ihre geplanten Downloads und Umwandlungen ab.
- Bieten zwei Mediatheken dieselbe Folge an, wird sie nur einmal geladen; die Fassung mit Staffel
  gewinnt, Kopien ohne Staffel werden nicht geladen.
- Der Player läuft mit höherer Priorität und ruckelt nicht, wenn der Rechner ausgelastet ist.
- (2.5.0 wurde nicht veröffentlicht; ein Lecktest schlug fehl.)

### 2.4.0 (08.11.2026)
- Meine Videos zeigt, welche Serien („✓ Komplett“) und Staffeln („Staffel 2 ✓“) komplett sind.
- Ein gemeinsamer Knopf zum Pausieren und Fortsetzen aller Aufträge; farbig, solange sie laufen.
- Schwarze Balken: Das Bild wird nur noch eingepasst, nie beschnitten; ffmpeg prüft dafür die
  ganze Datei, auch wenn sich das Seitenverhältnis mittendrin ändert.
- Weiterschauen ohne „Mit anderem Programm öffnen“.
- 10-Sekunden-Sprünge per Pfeiltaste blenden die Leiste nicht mehr ein.

### 2.3.1 (07.11.2026)
- Freie Suche in der Oberfläche: Enter im Suchfeld der Vorschau sucht in allen Mediatheken.
- Tastenkürzel: Strg+1–6 wählen die Reiter, Strg+F sucht, F5 lädt neu, F1 zeigt alle Kürzel.
  Das Menü hat „Erste Schritte“.
- Player: Bild im Bild beim Reiterwechsel, ? oder F1 blenden die Tasten ein, Tooltips nennen ihre
  Taste, 10-Sekunden-Sprünge ohne Wartezeit; das Mausrad verstellt die Zeitleiste nicht mehr.
- Meine Videos: jede Serie nur einmal, Filter nach Kategorie, nachträgliche AV1-Umwandlung.
- Jede Folge zeigt, wie viel davon gesehen ist („40 % · noch 25 min“), auch in der Vorschau.
- Der Reiter Bibliothek ist weg, „Downloads“ heißt jetzt „Warteschlange“.
- Einstellungen: AV1-Umwandlung als „Platz sparen“ mit den Stufen Gut, Sehr gut und Beste; der
  Ordner für die Programmdaten ist frei wählbar.
- „Fehlgeschlagene entfernen“ fragt nach und nennt die Größe der halbfertigen Dateien;
  Fehlermeldungen sagen, ob „Erneut versuchen“ hilft.

### 2.2.0 (06.11.2026)
- Der Player läuft im Hauptfenster statt in einem eigenen; im Vollbild verschwindet die Titelleiste.
- Springen mit den Pfeiltasten blendet die Leiste nicht mehr ein, die Zeitleiste blinkt nicht mehr.
  ↑/↓ regeln die Lautstärke mit kurzem Hinweis im Bild.
- Zoom im Player: „Schwarze Balken ausblenden“ (Taste Z) findet fest eingebrannte Balken und füllt
  das Fenster mit dem Inhalt; +/− zoomen stufenweise.
- Tonspur (A) und Untertitel (S) lassen sich während der Wiedergabe wechseln. Das Einschalten der
  Untertitel ließ den Player bisher hängen.
- Die AV1-Umwandlung schneidet schwarze Balken im Bild ab.
- Downloads und Umwandlung lassen sich getrennt anhalten.
- Neue Einstellungen: mit dem Computer starten (minimiert) und neue Folgen geladener Serien
  automatisch laden.
- Titelbilder erscheinen schneller: Sie bleiben im Speicher, und Titel ohne Bild fragen nicht bei
  jedem Laden erneut im Netz nach.

### 2.1.0 (06.11.2026)
- Die Downloadliste bleibt auch mit Tausenden Einträgen flüssig: Sie zeigt 100 Aufträge,
  „Weitere anzeigen“ holt die nächsten. Laufendes steht oben, dann Fehlgeschlagenes, Wartendes
  und Fertiges.
- Ein fertiger oder fehlgeschlagener Download lässt das Programm nicht mehr sekundenlang stocken.
- Neuer Knopf „Fehlgeschlagene entfernen“: nimmt alle Fehlschläge samt halbfertiger Dateien aus der
  Liste.

### 2.0.1 (06.11.2026)
- Neu für Windows: Installer ohne Administratorrechte von der Release-Seite auf GitHub, mit GTK,
  GStreamer, ffmpeg und curl. Die GPU-Umwandlung nutzt dort NVENC, QSV oder AMF.
- Updates: Kurz nach dem Start fragt das Programm bei GitHub nach einer neuen Version und
  installiert sie auf Wunsch, nach Prüfung der Prüfsumme. Abschaltbar in den Einstellungen.
- Eine Staffel lädt alle verfügbaren Folgen, auch wenn sie aus verschiedenen Mediatheken stammen.
- ORF, DW, Internet Archive und Wikimedia Commons entfallen.
- Version 2.0.0 wurde nie veröffentlicht.

### 1.9.0 (05.11.2026)
- Neuer Reiter „Statistik“: Sehzeit je Tag, Wochentag und Uhrzeit, meistgesehene und
  meistgeladene Titel, Downloads je Monat und Platz auf der Festplatte.
- „Meine Videos“: Filme, Folgen und ganze Serien in den Papierkorb verschieben, Fortschritt je
  Serie („3 von 10 gesehen“) und „Ordner prüfen“, das Speicherort und Verlauf abgleicht.
- Neue Quellen: ZDFinfo, phoenix, hr, SR, ARD alpha, tagesschau24, DW, funk, ARTE in fünf
  weiteren Sprachen, NRK (nur weltweit freigegebene Folgen), Internet Archive und Wikimedia Commons
  (gemeinfreie und frei lizenzierte Filme).

### 1.8.0 (05.11.2026)
- Sieben neue Mediatheken: ARTE, MDR, BR, SRF, ORF, KiKA und ZDFtivi.
- ARTE, SRF und ORF kommen als Stream und werden zu MP4 zusammengesetzt, bei ARTE mit allen
  Sprachfassungen als Tonspuren. Verschlüsselte Streams und Livesendungen lädt das Programm nicht.
- Bei SRF und ORF erscheinen nur weltweit freigegebene Titel.

### 1.7.0 (05.11.2026)
- Neuer Reiter „Meine Videos“: alles Geladene als Kacheln mit Bild, „Weiterschauen“ und „Zuletzt
  geladen“, Serien mit Staffeln und Folgen, gesehen/ungesehen per rechter Maustaste.
- Eingebauter Player (GStreamer): setzt an der letzten Stelle fort, spielt die nächste Folge,
  Ton- und Untertitelwahl, Vollbild und Tastensteuerung.
- Die Suche nach neuen Folgen zeigt deutlich, welche Serie gerade geprüft wird und wie weit sie
  ist, dazu ein Spinner in der Titelleiste.
- Schmale Fenster: Leisten brechen um, die Reiter werden zu Symbolen.

### 1.6.2 (31.10.2026)
- Adressen aus Antworten der Mediatheken werden geprüft, curl nutzt nur noch HTTP und HTTPS.
- Sehr lange Serien- und Folgentitel führen nicht mehr zu einem zu langen Dateinamen.
- Der Lizenztext liegt dem Paket bei.

### 1.6.1 (31.10.2026)
- Änderungen an Encoder und Qualität gelten sofort für alle offenen Aufträge.
- Lizenz GPL-3.0-or-later.

### 1.6.0 (31.10.2026)
- Netzkino als eigene Quelle. Dabei sind nur frei verfügbare Filme ohne Kopierschutz, NetzkinoPlus
  bleibt draußen. Bild, FSK und Genres kommen gleich mit der Filmliste.

### 1.5.0 (31.10.2026)
- Neue Seite „Neue Folgen“: Sie prüft jede Serie aus dem Verlauf, auch wenn sie nicht in der Vorschau
  steht.
- Neue Mediatheken: ZDFneo, ONE, WDR, SWR, NDR und rbb.
- Der Filter „Alle anzeigen“ entfällt.

### 1.4.2 (31.10.2026)
- Grünes Ausrufezeichen an Serien mit neuen Folgen, in Vorschau und Bibliothek. Es gilt für Serien,
  von denen schon etwas geladen ist. Eine Folge zählt erst ab ihrer Sendezeit als neu, weil Sender
  sie vorher online stellen.

### 1.4.1 (31.10.2026)
- Enthält die Änderungen von 1.4.0 mit korrekter Paketversion. 1.4.0 wurde nie veröffentlicht.

### 1.4.0 (31.10.2026, nicht veröffentlicht)
- Kategorien von IMDb, Sprachfilter und Warnzeichen für lückenhafte Staffeln.
- Vorübergehende Fehler beim Laden einer Seite gelten nicht mehr als dauerhaft. Einträge aus 1.3.0
  reparieren sich selbst.
- Titel ohne Seite bekommen ein Standbild aus dem Video.
- Gleiche Titel aus mehreren Mediatheken stehen nur noch einmal in der Liste.
- „Spielfilm“ ist keine Kategorie mehr, dafür gibt es „Ohne Kategorie“.
- Die Seite Suche entfällt.

### 1.3.0 (31.10.2026)
- ARD und 3sat kommen dazu, Suche und Vorschau laufen über mehrere Mediatheken.
- Umbenannt in Mediathek Downloader. Das Paket löst `zdf-downloader` ab, und `~/.zdf-downloader`
  zieht samt Warteschlange und Cacheordner-Einstellung nach `~/.mediathek-downloader` um.

### 1.2.0 (31.10.2026)
- Die Vorschau lässt sich nach den ZDF-Genres und nach Filmen oder Serien filtern.
- Ruht die Maus auf einer Kachel, zeigt ein Popup FSK, Länge, Datum, Kategorien, IMDb-Bewertung und
  Beschreibung. Die Bewertungen stammen aus der offiziellen Datendatei von IMDb.
- Listen und IMDb-Zuordnungen bleiben im Zwischenspeicher.
- Der IMDb-Knopf sitzt jetzt unter dem Bild.

### 1.1.1 (31.10.2026)
- Titelbilder vom zweiten ZDF-Bildserver werden geladen. Etwa jeder vierte Titel hat sein Bild
  dort, diese Titel galten bisher dauerhaft als „kein Bild“. Alte Merker gelten nicht mehr, neue
  laufen nach sieben Tagen ab.

### 1.1.0 (31.10.2026)
- Neue Startseite mit Kacheln für neue Filme und Serien, Detailansicht mit allen Staffeln.
- IMDb-Knopf an Filmen und Serien.
- Einstellbarer Ordner für die Titelbilder.

### 1.0.0 (31.10.2026)
- Erster Eintrag: Filme und Serien aus der ZDF-Mediathek laden, einzelne Folgen, Staffeln oder
  ganze Serien, mit Auswahl von Sprachen und Untertiteln.
- Pause, Tempolimit, Verlauf und auf Wunsch Umwandlung nach AV1.
- Grafische Oberfläche (GTK 3), Terminal-Version und Debian-Paket.
