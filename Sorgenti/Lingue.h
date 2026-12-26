#pragma once
// UI only. Keep the Italian source as a stable key. No save or race IDs
// depend on localized text. Order EN/US DE FR IT ES PT CZ PL RU.
#ifdef FC_RUNTIME
static BYTE *addon;
static unsigned fcLanguage(void){
 if(!addon)return 0;
 unsigned x=addon[0x1ff4];
 if(x>=6 && x<=8)return x;
 x=addon[0x1ff0];return x<6?x:0;
}
#else
static unsigned fcTestLanguage=3;
static unsigned fcLanguage(void){return fcTestLanguage;}
#endif
static const wchar_t *const fcLabels[][9]={
 {L"DRAFTING", L"VERFOLGER", L"ASPIRATION", L"Inseguimento", L"DRAFTING", L"DRAFTING", L"STÍHAČKA", L"WYPRZEDZANIE", L"ПРЕСЛЕДОВАНИЕ"},
 {L"DRIVING SKILLS", L"FAHRKÖNNEN", L"PILOTAGE", L"Tecniche di guida", L"HABILIDAD CONDUCIENDO", L"PERÍCIA DE CONDUÇÃO", L"JEZDECKÉ SCHOPNOSTI", L"UMIEJĘTNOŚCI", L"УРОКИ ВОЖДЕНИЯ"},
 {L"ELIMINATION", L"K.O.", L"ELIMINATION", L"Eliminazione", L"ELIMINACIÓN", L"ELIMINAÇÃO", L"K.O.", L"ELIMINACJE", L"ЗАЕЗД НА ВЫЛЕТ"},
 {L"RACING LINE", L"IDEALLINIE", L"TRAJECTOIRE", L"Traiettoria", L"LÍNEA DE CARRERA", L"LINHA DE CORRIDA", L"IDEÁLNÍ STOPA", L"LINIA WYŚCIGU", L"ГОНКА ПО ЛИНИИ"},
 {L"STANDARD RACE", L"STANDARDRENNEN", L"COURSE STANDARD", L"Gara standard", L"CARRERA ESTÁNDAR", L"CORRIDA NORMAL", L"STANDARDNÍ ZÁVOD", L"WYŚCIG", L"ОБЫЧНАЯ ГОНКА"},
 {L"SECONDS OUT", L"SEKUNDENJAGD", L"BONUS", L"Fuori Secondi", L"SEGUNDOS FUERA", L"SEGUNDOS FORA", L"ODČÍTÁNÍ ČASU", L"ZNIKAJĄCE SEKUNDY", L"ПОГОНЯ ЗА ВРЕМЕНЕМ"},
 {L"TIME ATTACK", L"ZEITFAHREN", L"CONTRE LA MONTRE", L"SFIDA A TEMPO", L"CONTRARRELOJ", L"CONTRA-RELÓGIO", L"ZÁVOD NA ČAS", L"ATAK NA CZAS", L"ГОНКА НА ВРЕМЯ"},
 {L"DUEL", L"DUELL", L"DUEL", L"Duello", L"DUELO", L"DUELO", L"DUEL", L"POJEDYNEK", L"ДУЭЛЬ"},
 {L"LIVING LEGENDS", L"LEGENDEN AUF RÄDERN", L"LEGENDES VIVANTES", L"Leggende viventi", L"LEYENDAS VIVAS", L"LENDAS VIVAS", L"ŽIJÍCÍ LEGENDY", L"ŻYWE LEGENDY", L"ЖИВЫЕ ЛЕГЕНДЫ"},
 {L"MOVIE STARS", L"FILMSTARS", L"STARS DU CINEMA", L"Stelle del cinema", L"ESTRELLAS DE CINE", L"ESTRELAS DE CINEMA", L"FILMOVÉ HVĚZDY", L"GWIAZDY EKRANU", L"ЗВЕЗДЫ КИНО"},
 {L"SVT", L"SVT", L"SVT", L"SVT", L"SVT", L"SVT", L"SVT", L"SPORTOWE", L"SVT"},
 {L"CONCEPT", L"KONZEPT", L"CONCEPT", L"Concept", L"CONCEPTO", L"CONCEPT", L"KONCEPT", L"PROTOTYP", L"ПРОТОТИПЫ"},
 {L"CUSTOM", L"CUSTOM", L"CUSTOM", L"Personalizzate", L"CLIENTE", L"PERSONALIZADO", L"VLASTNÍ", L"WŁASNY", L"РАЛЛИЙНЫЕ"},
 {L"OFF ROAD", L"OFFROAD", L"TOUT TERRAIN", L"Fuoristrada", L"TODOTERRENO", L"OFF ROAD", L"OFF ROAD", L"TERENOWE", L"ВНЕДОРОЖНИКИ"},
 {L"STOCK CAR", L"STOCK CAR", L"STOCK CAR", L"Stock Car", L"COCHE DE STOCK", L"STOCK CAR", L"STOCK", L"SERYJNE", L"СТОК-КАРЫ"},
 {L"EASY", L"LEICHT", L"FACILE", L"Facile", L"FÁCIL", L"FÁCIL", L"LEHKÁ", L"ŁATWA", L"ЛЕГКО"},
 {L"MEDIUM", L"MITTEL", L"MOYEN", L"Medio", L"MEDIA", L"MÉDIO", L"STŘEDNÍ", L"ŚREDNI", L"СРЕДНЕ"},
 {L"HARD", L"SCHWER", L"DIFFICILE", L"Difficile", L"DIFÍCIL", L"DIFÍCIL", L"TĚŽKÁ", L"TRUDNA", L"ТРУДНО"},
 {L"VEHICLE:", L"FAHRZEUG:", L"VEHICULE:", L"VEICOLO:", L"VEHÍCULO:", L"VEÍCULO:", L"AUTO:", L"POJAZD:", L"МАШИНА:"},
 {L"TRACK:", L"STRECKE:", L"CIRCUIT:", L"PISTA:", L"CIRCUITO:", L"CIRCUITO:", L"TRAŤ:", L"TOR:", L"ТРАССА:"},
 {L"TYPE:", L"TYP:", L"TYPE:", L"MODALITÀ:", L"TIPO:", L"TIPO:", L"TYP:", L"TYP:", L"ТИП:"},
 {L"ROUTE 50", L"ROUTE 50", L"ROUTE 50", L"ROUTE 50", L"RUTA 50", L"ROUTE 50", L"ROUTE 50", L"TRASA 50", L"50-ОЕ ШОССЕ"},
 {L"BAY BRIDGE", L"BAY BRIDGE", L"PONT DE LA BAIE", L"BAY BRIDGE", L"PUENTE DE LA BAHÍA", L"PONTE DA BAÍA", L"BAY BRIDGE", L"MOST NAD ZATOKĄ", L"МОСТ ЧЕРЕЗ ЗАЛИВ"},
 {L"PORT SIDE", L"PORT SIDE", L"LE PORT", L"PORT SIDE", L"PUERTO", L"BEIRA-MAR", L"PORT SIDE", L"PORT SIDE", L"ПОРТ"},
 {L"MILITARY BASE", L"MILITÄRBASIS", L"BASE MILITAIRE", L"BASE MILITARE", L"BASE MILITAR", L"BASE MILITAR", L"MILITARY BASE", L"BAZA WOJSKOWA", L"ВОЕННАЯ БАЗА"},
 {L"GHOST TOWN", L"GHOST TOWN", L"VILLE FANTOME", L"GHOST TOWN", L"CIUDAD FANTASMA", L"CIDADE-FANTASMA", L"GHOST TOWN", L"MIASTO DUCHÓW", L"ГОРОД ПРИЗРАК"},
 {L"OLD RAIL ROAD", L"OLD RAIL ROAD", L"LE CHEMIN DE FER", L"VECCHIA FERROVIA", L"CARRETERA DEL VIEJO FERROCARRIL", L"ESTRADA VELHA", L"OLD RAIL ROAD", L"STARA KOLEJ", L"СТАРАЯ ЖЕЛЕЗНАЯ ДОРОГА"},
 {L"DEER CREEK", L"DEER CREEK", L"CRIQUE DES DAIMS", L"DEER CREEK", L"CALA DEL VENADO", L"GARGANTA DOS ALCES", L"DEER CREEK", L"DEER CREEK", L"ЛОСИНАЯ БУХТА"},
 {L"PALM VIEW", L"PALM VIEW", L"LA PLAGE", L"PALM VIEW", L"BOULEVARD", L"PALMEIRAS", L"PALM VIEW", L"PALM VIEW", L"ПАЛЬМОВАЯ ВЕТВЬ"},
 {L"OCEAN DRIVE", L"OCEAN DRIVE", L"PROMENADE DE LA PLAGE", L"OCEAN DRIVE", L"PASEO POR EL OCÉANO", L"MARGINAL", L"OCEAN DRIVE", L"OCEAN DRIVE", L"ВДОЛЬ ОКЕАНА"},
 {L"TEMPLE RUINS", L"TEMPLE RUINS", L"TEMPLE EN RUINES", L"ROVINE DEL TEMPIO", L"RUINAS DEL TEMPLO", L"RUÍNAS DO TEMPLO", L"TEMPLE RUINS", L"RUINY ŚWIĄTYNI", L"РУИНЫ ХРАМА"},
 {L"VOLCANO", L"VULKAN", L"VOLCAN", L"VULCANO", L"VOLCÁN", L"VULCÃO", L"SOPKA", L"WULKAN", L"ВУЛКАН"},
 {L"GREAT FALLS", L"GREAT FALLS", L"GRANDES CHUTES", L"GREAT FALLS", L"CASCADA", L"GRANDES CASCATAS", L"GREAT FALLS", L"WIELKI WODOSPAD", L"ВЕЛИКИЙ ВОДОПАД"},
 {L"ROCK CITY RACEWAY", L"ROCK CITY RACEWAY", L"CIRCUIT DE LA VILLE DU ROCK", L"ROCK CITY RACEWAY", L"CARRERA DE ROCK CITY", L"CIRCUITO DE ROCK CITY", L"ROCK CITY RACEWAY", L"ROCK CITY RACEWAY", L"ТРАССА \"РОК-СИТИ\""},
 {L"BLACK RIDGE SPEEDWAY", L"BLACK RIDGE SPEEDWAY", L"AUTOROUTE DE BLACK RIDGE", L"BLACK RIDGE SPEEDWAY", L"AUTOPISTA DEL RISCO NEGRO", L"CIRCUITO DE BLACK RIDGE", L"BLACK RIDGE SPEEDWAY", L"BLACK RIDGE SPEEDWAY", L"ТРАССА \"BLACK RIDGE\""},
 {L"INTERNATIONAL RACEWAY", L"INTERNATIONAL RACEWAY", L"CIRCUIT INTERNATIONAL", L"INTERNATIONAL RACEWAY", L"CARRERA INTERNACIONAL", L"CIRCUITO INTERNACIONAL", L"INTERNATIONAL RACEWAY", L"MIĘDZYNARODOWY TOR WYŚCIGOWY", L"МЕЖДУНАРОДНАЯ ТРАССА"},
 {L"CLUB RACEWAY", L"CLUB RACEWAY", L"CIRCUIT DU CLUB", L"CLUB RACEWAY", L"CARRERA DE CLUB", L"CIRCUITO DO CLUBE", L"CLUB RACEWAY", L"CLUB RACEWAY", L"АВТОСТРАДА"},
 {L"Overtake", L"Überholen", L"Dépassement", L"Sorpasso", L"Adelantar", L"Ultrapassar", L"Předjíždění", L"Wyprzedzanie", L"Обгон"},
 {L"Relay", L"Staffel", L"Relais", L"Staffetta", L"Relevos", L"Revezamento", L"Štafeta", L"Sztafeta", L"Эстафета"},
 {L"Vintage", L"Historisch", L"Historiques", L"Storiche", L"Históricos", L"Históricos", L"Historické", L"Zabytkowe", L"Ретро"},
 {L"American cars", L"US-Fahrzeuge", L"Américaines", L"Americane", L"Americanos", L"Americanos", L"Americké vozy", L"AMERYKAŃSKIE", L"Американские"},
 {L"Pick-ups", L"Pick-ups", L"Pick-up", L"Pick-up", L"Camionetas", L"Pick-ups", L"Pick-upy", L"Pick-upy", L"Пикапы"},
 {L"Coupés", L"Coupés", L"Coupés", L"Coupé", L"Cupés", L"Cupês", L"Kupé", L"Coupe", L"Купе"},
 {L"Global challenge", L"Globale Challenge", L"Défi mondial", L"Sfida globale", L"Desafío mundial", L"Desafio global", L"Světová výzva", L"Światowe wyzwanie", L"Мировой вызов"},
 {L"Rally and pick-ups", L"Rallye und Pick-ups", L"Rallye et pick-up", L"Rally e pick-up", L"Rally y camionetas", L"Rali e pick-ups", L"Rallye a pick-upy", L"Rajdy i pick-upy", L"Ралли и пикапы"},
 {L"Size matters", L"Größe zählt", L"La taille compte", L"Le dimensioni contano", L"El tamaño importa", L"O tamanho importa", L"Na velikosti záleží", L"Rozmiar ma znaczenie", L"Размер важен"},
 {L"GT world", L"GT-Welt", L"Le monde GT", L"Il mondo GT", L"El mundo GT", L"O mundo GT", L"Svět GT", L"Świat GT", L"Мир GT"},
 {L"Locked", L"Gesperrt", L"Verrouillé", L"Bloccata", L"Bloqueado", L"Bloqueado", L"Zamčeno", L"Zablokowane", L"Закрыто"},
 {L"Super hard", L"Extrem schwer", L"Très difficile", L"Super difficile", L"Muy difícil", L"Muito difícil", L"Velmi těžká", L"Bardzo trudny", L"Очень сложно"},
 {L"Normal", L"Normal", L"Normal", L"Normale", L"Normal", L"Normal", L"Normální", L"Normalnie", L"Обычное"},
 {L"Reverse", L"Rückwärts", L"Inversé", L"Inverso", L"Inverso", L"Inverso", L"Opačně", L"Odwrotnie", L"Обратное"},
 {L"Oval 1 FR3", L"Oval 1 FR3", L"Ovale 1 FR3", L"Ovale 1 FR3", L"Óvalo 1 FR3", L"Oval 1 FR3", L"Ovál 1 FR3", L"Owal 1 FR3", L"Овал 1 FR3"},
 {L"Oval 2 FR3", L"Oval 2 FR3", L"Ovale 2 FR3", L"Ovale 2 FR3", L"Óvalo 2 FR3", L"Oval 2 FR3", L"Ovál 2 FR3", L"Owal 2 FR3", L"Овал 2 FR3"},
 {L"GO TO PAGE %d", L"ZU SEITE %d", L"ALLER À LA PAGE %d", L"VAI ALLA PAGINA %d", L"IR A LA PÁGINA %d", L"IR PARA A PÁGINA %d", L"NA STRÁNKU %d", L"PRZEJDŹ DO STRONY %d", L"НА СТРАНИЦУ %d"},
 {L"PAGE:", L"SEITE:", L"PAGE :", L"PAGINA:", L"PÁGINA:", L"PÁGINA:", L"STRANA:", L"STRONA:", L"СТРАНИЦА:"},
 {L"CHOOSE DRIVER", L"FAHRER WÄHLEN", L"CHOISIR PILOTE", L"SCEGLI PILOTA", L"ELEGIR PILOTO", L"ESCOLHER PILOTO", L"VYBRAT JEZDCE", L"WYBIERZ KIEROWCĘ", L"ВЫБРАТЬ ГОНЩИКА"},
 {L" (REV.)", L" (RÜCK.)", L" (INV.)", L" (INV.)", L" (INV.)", L" (INV.)", L" (OPAČ.)", L" (ODW.)", L" (ОБР.)"},
 {L" (REVERSE)", L" (RÜCKWÄRTS)", L" (INVERSÉ)", L" (INVERSO)", L" (INVERSO)", L" (INVERSO)", L" (OPAČNĚ)", L" (ODWROTNIE)", L" (ОБРАТНО)"},
 {L"REVERSE DIRECTION", L"RÜCKWÄRTS", L"SENS INVERSE", L"SENSO INVERSO", L"SENTIDO INVERSO", L"SENTIDO INVERSO", L"OPAČNÝ SMĚR", L"KIERUNEK ODWROTNY", L"ОБРАТНОЕ НАПРАВЛЕНИЕ"},
 {L"NORMAL DIRECTION", L"NORMALE RICHTUNG", L"SENS NORMAL", L"SENSO NORMALE", L"SENTIDO NORMAL", L"SENTIDO NORMAL", L"NORMÁLNÍ SMĚR", L"KIERUNEK NORMALNY", L"ОБЫЧНОЕ НАПРАВЛЕНИЕ"},
 {L"YOU UNLOCKED A NEW TOKEN", L"NEUE MARKE FREIGESCHALTET", L"NOUVEAU JETON DÉBLOQUÉ", L"HAI SBLOCCATO UN NUOVO GETTONE", L"HAS DESBLOQUEADO UNA FICHA", L"NOVA FICHA DESBLOQUEADA", L"ZÍSKÁVÁŠ NOVÝ ŽETON", L"ODBLOKOWANO NOWY ŻETON", L"ОТКРЫТ НОВЫЙ ЖЕТОН"},
 {L"%ls - Token %d", L"%ls - Marke %d", L"%ls - Jeton %d", L"%ls - Gettone %d", L"%ls - Ficha %d", L"%ls - Ficha %d", L"%ls - Žeton %d", L"%ls - Żeton %d", L"%ls - Жетон %d"},
 {L"Generation", L"Generation", L"Génération", L"Generazione", L"Generación", L"Geração", L"Generace", L"Pokolenie", L"Поколение"},
 {L"%ls - TOKEN %d", L"%ls - MARKE %d", L"%ls - JETON %d", L"%ls - GETTONE %d", L"%ls - FICHA %d", L"%ls - FICHA %d", L"%ls - ŽETON %d", L"%ls - ŻETON %d", L"%ls - ЖЕТОН %d"},
 {L"Slipstream your rivals before time runs out.", L"Fahre vor Ablauf der Zeit im Windschatten der Gegner.", L"Prenez l'aspiration de vos rivaux à temps.", L"Prendi la scia degli avversari prima che scada il tempo.", L"Aprovecha el rebufo antes de que se agote el tiempo.", L"Aproveita o cone de ar antes de acabar o tempo.", L"JEĎ V ZÁVĚTŘÍ SOUPEŘŮ, NEŽ VYPRŠÍ ČAS.", L"JEDŹ W CIENIU AERODYNAMICZNYM RYWALI PRZED UPŁYWEM CZASU.", L"Успей пристроиться в воздушный мешок за соперниками."},
 {L"Drive through gates to gain time.", L"Durchfahre die Tore für mehr Zeit.", L"Franchissez les portes pour gagner du temps.", L"Attraversa le porte per guadagnare tempo.", L"Cruza las puertas para ganar tiempo.", L"Passa pelas portas para ganhar tempo.", L"Projížděj branami a získej čas.", L"Przejeżdżaj przez bramki, aby zyskać czas.", L"Проезжай через ворота, чтобы получить время."},
 {L"Avoid elimination and win the race.", L"Vermeide das Ausscheiden und gewinne.", L"Évitez l'élimination et gagnez.", L"Evita l'eliminazione e vinci la gara.", L"Evita la eliminación y gana.", L"Evita a eliminação e vence.", L"Vyhni se vyřazení a vyhraj.", L"Unikaj eliminacji i wygraj.", L"Избеги выбывания и выиграй гонку."},
 {L"Follow the racing line and beat the clock.", L"Folge der Ideallinie und schaffe das Zeitlimit.", L"Suivez la trajectoire dans le temps imparti.", L"Segui la traiettoria e batti il tempo limite.", L"Sigue la trazada dentro del tiempo límite.", L"Segue a trajetória dentro do tempo limite.", L"Drž se ideální stopy a dodrž časový limit.", L"Trzymaj się linii jazdy i zmieść się w czasie.", L"Держись траектории и уложись в срок."},
 {L"Cross the line first.", L"Überquere als Erster die Ziellinie.", L"Franchissez la ligne en tête.", L"Taglia il traguardo per primo.", L"Cruza la meta en primer lugar.", L"Cruza a meta em primeiro.", L"PROJEĎ CÍLEM JAKO PRVNÍ.", L"Dotrzyj do mety jako pierwszy.", L"Финишируй первым."},
 {L"Collect bonuses and beat the clock.", L"Sammle Boni und schaffe das Zeitlimit.", L"Prenez les bonus et battez le chrono.", L"Raccogli i bonus e batti il tempo limite.", L"Recoge los bonus y bate el tiempo límite.", L"Recolhe os bónus e vence o relógio.", L"Sbírej bonusy a dodrž časový limit.", L"Zbieraj premie i zmieść się w czasie.", L"Собери бонусы и уложись в срок."},
 {L"Finish within the time limit.", L"Erreiche das Ziel vor Ablauf der Zeit.", L"Terminez dans le temps imparti.", L"Completa la prova entro il tempo limite.", L"Termina dentro del tiempo límite.", L"Termina dentro do tempo limite.", L"Dokonči závod v limitu.", L"UKOŃCZ PRÓBĘ W LIMICIE CZASU.", L"Успей финишировать вовремя."},
 {L"Beat your rivals one by one.", L"Besiege die Gegner nacheinander.", L"Battez vos adversaires un à un.", L"Batti gli sfidanti uno alla volta.", L"Vence a tus rivales uno a uno.", L"Vence os rivais um a um.", L"Poraz soupeře jednoho po druhém.", L"Pokonaj rywali po kolei.", L"Побеждай соперников по очереди."},
 {L"Use turbo to finish first.", L"Nutze den Turbo und werde Erster.", L"Utilisez le turbo pour gagner.", L"Usa il turbo per arrivare primo.", L"Usa el turbo para ganar.", L"Usa o turbo para vencer.", L"Použij turbo a vyhraj.", L"Użyj turbo i wygraj.", L"Включай турбо и финишируй первым."},
 {L"Make the required number of passes.", L"Überhole so oft wie gefordert.", L"Effectuez les dépassements requis.", L"Esegui i sorpassi richiesti.", L"Realiza los adelantamientos necesarios.", L"Faz as ultrapassagens necessárias.", L"PŘEDJEĎ POŽADOVANÝ POČET VOZŮ.", L"WYKONAJ WYMAGANĄ LICZBĘ WYPRZEDZEŃ.", L"Выполни нужное число обгонов."},
 {L"Switch cars during the race and win.", L"Wechsle unterwegs das Auto und gewinne.", L"Changez de voiture en course et gagnez.", L"Cambia vettura durante la gara e arriva primo.", L"Cambia de coche durante la carrera y gana.", L"Muda de carro durante a corrida e vence.", L"Vyměň vůz během závodu a vyhraj.", L"ZMIEŃ AUTO W TRAKCIE WYŚCIGU I WYGRAJ.", L"Смени машину во время гонки и победи."},
 {L"Drift to score points. Reach the target and finish in time.", L"Drifte bis zur Zielpunktzahl und erreiche rechtzeitig das Ziel.", L"Marquez les points requis en dérapant et finissez à temps.", L"Accumula punti in derapata e taglia il traguardo con i punti richiesti prima che scada il tempo.", L"Derrapa para lograr los puntos y cruza la meta a tiempo.", L"Derrapa para atingir os pontos e cruza a meta a tempo.", L"ZÍSKEJ BODY DRIFTEM A PROJEĎ CÍLEM V LIMITU.", L"ZDOBĄDŹ PUNKTY W POŚLIZGU I UKOŃCZ PRÓBĘ NA CZAS.", L"Набери очки в заносах и успей финишировать."},
 {L"lap", L"Runde", L"tour", L"giro", L"vuelta", L"volta", L"kolo", L"okrążenie", L"круг"},
 {L"laps", L"Runden", L"tours", L"giri", L"vueltas", L"voltas", L"kola", L"okrążenia", L"круга"},
 {L"opponent", L"Gegner", L"adversaire", L"avversario", L"rival", L"rival", L"soupeř", L"rywal", L"соперник"},
 {L"opponents", L"Gegner", L"adversaires", L"avversari", L"rivales", L"rivais", L"soupeři", L"rywale", L"соперника"},
 {L"Cannot start the challenge.", L"Challenge kann nicht starten.", L"Impossible de lancer le défi.", L"Impossibile avviare la sfida.", L"No se puede iniciar el desafío.", L"Não foi possível iniciar o desafio.", L"Výzvu nelze spustit.", L"Nie można rozpocząć wyzwania.", L"Не удалось начать испытание."},
 {L"Movie chases", L"Kinoreife Jagden", L"Poursuites de cinéma", L"Inseguimenti da film", L"Persecuciones de cine", L"Perseguições de cinema", L"Filmové honičky", L"Filmowe pościgi", L"Кинопогони"},
 {L"Off-road fury", L"Geländefieber", L"Fureur tout-terrain", L"Furia fuoristrada", L"Furia todoterreno", L"Fúria todo-o-terreno", L"Terénní běsnění", L"Szał w terenie", L"Ярость бездорожья"},
 {L"A classic challenge", L"Klassische Challenge", L"Défi classique", L"Una sfida classica", L"Un desafío clásico", L"Um desafio clássico", L"Klasická výzva", L"Klasyczne wyzwanie", L"Классический вызов"},
 {L"Truck races", L"Truckrennen", L"Courses de camions", L"Gare fra camion", L"Carreras de camiones", L"Corridas de camiões", L"ZÁVODY NÁKLAĎÁKŮ", L"Wyścigi ciężarówek", L"Гонки грузовиков"},
 {L"Special vehicles", L"Spezialfahrzeuge", L"Véhicules spéciaux", L"Veicoli speciali", L"Vehículos especiales", L"Veículos especiais", L"Speciální vozy", L"Pojazdy specjalne", L"Особые машины"},
 {L"Coupé battle", L"Coupé-Duell", L"Guerre des coupés", L"Guerra tra coupé", L"Guerra de cupés", L"Guerra de cupês", L"Souboj kupé", L"Bitwa coupe", L"Битва купе"},
 {L"Original races", L"Originalrennen", L"Courses originales", L"Gare originali", L"Carreras originales", L"Corridas originais", L"Původní závody", L"Oryginalne wyścigi", L"Оригинальные гонки"},
 {L"Rally vs trucks", L"Rallye vs Trucks", L"Rallye contre camions", L"Rally vs camion", L"Rally contra camiones", L"Rali contra camiões", L"RALLYE PROTI NÁKLAĎÁKŮM", L"Rajdy kontra ciężarówki", L"Ралли и грузовики"},
 {L"Stock Car circuit", L"Stock-Car-Strecke", L"Circuit Stock Car", L"Il circuito Stock Car", L"Circuito Stock Car", L"Circuito Stock Car", L"Okruh Stock Car", L"Tor Stock Car", L"Трасса Stock Car"},
 {L"FORD RACING 3 BADGES", L"FORD RACING 3 ABZEICHEN", L"ÉCUSSONS FORD RACING 3", L"SCUDETTI FORD RACING 3", L"INSIGNIAS FORD RACING 3", L"EMBLEMAS FORD RACING 3", L"ODZNAKY FORD RACING 3", L"ODZNAKI FORD RACING 3", L"ЗНАЧКИ FORD RACING 3"},
 {L"FORD CHALLENGE TOKENS  %d/4", L"FORD CHALLENGE MARKEN  %d/4", L"JETONS FORD CHALLENGE  %d/4", L"GETTONI FORD CHALLENGE  %d/4", L"FICHAS FORD CHALLENGE  %d/4", L"FICHAS FORD CHALLENGE  %d/4", L"ŽETONY FORD CHALLENGE  %d/4", L"ŻETONY FORD CHALLENGE  %d/4", L"ЖЕТОНЫ FORD CHALLENGE  %d/4"},
 {L"FORD COMPETITION CUPS  %d/2", L"FORD WETTBEWERBSPOKALE  %d/2", L"COUPES COMPÉTITION FORD  %d/2", L"COPPE COMPETIZIONE FORD  %d/2", L"COPAS COMPETICIÓN FORD  %d/2", L"TAÇAS COMPETIÇÃO FORD  %d/2", L"POHÁRY SOUTĚŽE FORD  %d/2", L"PUCHARY FORD  %d/2", L"КУБКИ СОРЕВНОВАНИЙ FORD  %d/2"},
 {L"all off-road vehicles", L"allen Geländewagen", L"tous les tout-terrain", L"tutti i fuoristrada", L"todos los todoterreno", L"todos os todo-o-terreno", L"všechny terénní vozy", L"wszystkie terenówki", L"все внедорожники"},
 {L"all Classic cars", L"allen Klassikern", L"toutes les classiques", L"tutte le Classic", L"todos los clásicos", L"todos os clássicos", L"všechny klasické vozy", L"wszystkie klasyki", L"все классические авто"},
 {L"Win on Medium or Hard with %ls. Events %d/%d.", L"Gewinne auf Mittel oder Schwer mit %ls. Rennen %d/%d.", L"Gagnez en moyen ou difficile avec %ls. Épreuves %d/%d.", L"Vinci a Medio o Difficile con %ls. Prove %d/%d.", L"Gana en medio o difícil con %ls. Pruebas %d/%d.", L"Vence em médio ou difícil com %ls. Provas %d/%d.", L"Vyhraj na střední nebo těžkou obtížnost. Vozy: %ls. Závody %d/%d.", L"Wygraj na średnim lub trudnym. Auta: %ls. Próby %d/%d.", L"Победи на среднем или сложном уровне. Авто: %ls. Гонки %d/%d."},
 {L"Complete %ls on Medium or Hard. Events %d/%d.", L"Schließe %ls auf Mittel oder Schwer ab. Rennen %d/%d.", L"Terminez %ls en moyen ou difficile. Épreuves %d/%d.", L"Completa %ls a Medio o Difficile. Prove %d/%d.", L"Completa %ls en medio o difícil. Pruebas %d/%d.", L"Completa %ls em médio ou difícil. Provas %d/%d.", L"Dokonči %ls na střední nebo těžkou obtížnost. Závody %d/%d.", L"UKOŃCZ %ls NA ŚREDNIM LUB TRUDNYM. PRÓBY %d/%d.", L"Пройди %ls на среднем или сложном уровне. Гонки %d/%d."},
 {L"Badge earned! You won all four challenges.", L"Abzeichen erhalten! Alle vier Challenges gewonnen.", L"Écusson gagné ! Les quatre défis sont remportés.", L"Scudetto conquistato! Hai vinto tutte e quattro le sfide.", L"¡Insignia ganada! Has ganado los cuatro desafíos.", L"Emblema ganho! Venceste os quatro desafios.", L"Získáváš odznak za výhru ve všech čtyřech výzvách!", L"Odznaka zdobyta! Wszystkie cztery wyzwania wygrane.", L"Значок получен! Все четыре испытания пройдены."},
 {L"Win on any difficulty with %ls at %ls (%ls).", L"Gewinne auf beliebiger Stufe mit %ls auf %ls (%ls).", L"Gagnez à tout niveau avec %ls sur %ls (%ls).", L"Vinci a qualsiasi difficoltà con %ls su %ls (%ls).", L"Gana en cualquier nivel con %ls en %ls (%ls).", L"Vence em qualquer nível com %ls em %ls (%ls).", L"Vyhraj na libovolnou obtížnost s vozem %ls na %ls (%ls).", L"Wygraj na dowolnym poziomie autem %ls na %ls (%ls).", L"Победи на любой сложности на %ls. Трасса %ls (%ls)."},
 {L"Win on Hard with %ls. %ls - %ls (%ls).", L"Gewinne auf Schwer mit %ls. %ls - %ls (%ls).", L"Gagnez en difficile avec %ls. %ls - %ls (%ls).", L"Vinci a Difficile con %ls. %ls - %ls (%ls).", L"Gana en difícil con %ls. %ls - %ls (%ls).", L"Vence em difícil com %ls. %ls - %ls (%ls).", L"Vyhraj na těžkou obtížnost s vozem %ls. %ls - %ls (%ls).", L"Wygraj na trudnym poziomie autem %ls. %ls - %ls (%ls).", L"Победи на сложном уровне на %ls. %ls - %ls (%ls)."},
 {L"Congratulations! You won the Ford Challenge trophy and unlocked Super Hard.", L"Glückwunsch! Ford Challenge-Trophäe gewonnen und Extrem schwer freigeschaltet.", L"Bravo ! Trophée Ford Challenge remporté et niveau Très difficile débloqué.", L"Congratulazioni! Hai conquistato il trofeo Ford Challenge e sbloccato la modalità Super difficile.", L"¡Enhorabuena! Trofeo Ford Challenge ganado y nivel Muy difícil desbloqueado.", L"Parabéns! Ganhaste o troféu Ford Challenge e desbloqueaste Muito difícil.", L"Gratulujeme! Získáváš trofej Ford Challenge a odemykáš velmi těžkou obtížnost.", L"Gratulacje! Masz trofeum Ford Challenge i dostęp do bardzo trudnego poziomu.", L"Поздравляем! Получен трофей Ford Challenge и открыт уровень Очень сложно."},
 {L"Congratulations! You won every challenge on Hard and unlocked Super Hard.", L"Glückwunsch! Alle Challenges auf Schwer gewonnen. Extrem schwer ist freigeschaltet.", L"Bravo ! Tous les défis réussis en difficile. Niveau Très difficile débloqué.", L"Congratulazioni! Hai vinto tutte le sfide a Difficile e sbloccato la modalità Super difficile.", L"¡Enhorabuena! Has ganado todos los desafíos en difícil. Muy difícil desbloqueado.", L"Parabéns! Venceste todos os desafios em difícil e desbloqueaste Muito difícil.", L"Gratulujeme! Všechny výzvy na těžkou obtížnost jsou splněny. Odemčeno: Velmi těžká.", L"Gratulacje! Wszystkie wyzwania na trudnym poziomie wygrane. Odblokowano bardzo trudny.", L"Поздравляем! Все испытания пройдены на сложном уровне. Открыт уровень Очень сложно."},
 {L"Congratulations! You won the Ford Challenge trophy.", L"Glückwunsch! Ford Challenge-Trophäe gewonnen.", L"Bravo ! Trophée Ford Challenge remporté.", L"Congratulazioni! Hai conquistato il trofeo Ford Challenge.", L"¡Enhorabuena! Has ganado el trofeo Ford Challenge.", L"Parabéns! Ganhaste o troféu Ford Challenge.", L"Gratulujeme! Získáváš trofej Ford Challenge.", L"Gratulacje! Trofeum Ford Challenge zdobyte.", L"Поздравляем! Получен трофей Ford Challenge."},
 {L"Congratulations! You won the Ford Collection trophy.", L"Glückwunsch! Ford Collection-Trophäe gewonnen.", L"Bravo ! Trophée Ford Collection remporté.", L"Congratulazioni! Hai conquistato il trofeo Ford Collection.", L"¡Enhorabuena! Has ganado el trofeo Ford Collection.", L"Parabéns! Ganhaste o troféu Ford Collection.", L"Gratulujeme! Získáváš trofej Ford Collection.", L"Gratulacje! Trofeum Ford Collection zdobyte.", L"Поздравляем! Получен трофей Ford Collection."},
 {L"Congratulations! You won the final trophy and the Ford Legend medal.", L"Glückwunsch! Letzte Trophäe und Ford-Legende-Medaille gewonnen.", L"Bravo ! Trophée final et médaille Légende Ford remportés.", L"Congratulazioni! Hai conquistato il trofeo finale e la medaglia Leggenda Ford.", L"¡Enhorabuena! Trofeo final y medalla Leyenda Ford ganados.", L"Parabéns! Ganhaste o troféu final e a medalha Lenda Ford.", L"Gratulujeme! Získáváš poslední trofej a medaili Legenda Ford.", L"Gratulacje! Masz ostatnie trofeum i medal Legendy Forda.", L"Поздравляем! Получены последний трофей и медаль Легенда Ford."},
 {L"Save failed. Check free space and folder permissions.", L"Speichern fehlgeschlagen. Speicherplatz und Rechte prüfen.", L"Échec de sauvegarde. Vérifiez l'espace et les droits.", L"Salvataggio non riuscito. Controlla lo spazio e i permessi della cartella dei progressi.", L"Error al guardar. Comprueba el espacio y los permisos.", L"Erro ao guardar. Verifica o espaço e as permissões.", L"Uložení selhalo. Zkontroluj místo a oprávnění.", L"BŁĄD ZAPISU. SPRAWDŹ MIEJSCE I UPRAWNIENIA.", L"Ошибка сохранения. Проверь место на диске и права доступа."},
 {L"Choose a driver profile in Single Player.", L"Wähle ein Fahrerprofil im Einzelspielermodus.", L"Choisissez un profil en mode solo.", L"Seleziona un profilo pilota nel menu Giocatore singolo.", L"Elige un perfil en Un jugador.", L"Escolhe um perfil no modo individual.", L"Vyber profil v režimu jednoho hráče.", L"Wybierz profil w trybie dla jednego gracza.", L"Выбери профиль в одиночной игре."},
 {L"Profile busy or save folder not writable.", L"Profil belegt oder Ordner schreibgeschützt.", L"Profil occupé ou dossier en lecture seule.", L"Profilo occupato o cartella dei salvataggi non scrivibile.", L"Perfil ocupado o carpeta de solo lectura.", L"Perfil ocupado ou pasta só de leitura.", L"Profil je používán nebo nelze zapisovat.", L"PROFIL ZAJĘTY LUB BRAK UPRAWNIEŃ DO ZAPISU.", L"ПРОФИЛЬ ЗАНЯТ ИЛИ ЗАПИСЬ ЗАПРЕЩЕНА."},
 {L"Cannot read Ford Challenge save.", L"Ford Challenge-Spielstand nicht lesbar.", L"Sauvegarde Ford Challenge illisible.", L"Salvataggio Ford Challenge non leggibile.", L"Partida de Ford Challenge ilegible.", L"Dados de Ford Challenge ilegíveis.", L"Uloženou hru Ford Challenge nelze načíst.", L"Nie można odczytać zapisu Ford Challenge.", L"Не удалось прочитать сохранение Ford Challenge."},
 {L"Cannot read driver progress.", L"Fortschritt nicht lesbar.", L"Progression du pilote illisible.", L"Impossibile leggere i progressi del pilota.", L"No se puede leer el progreso.", L"Não foi possível ler o progresso.", L"Postup jezdce nelze načíst.", L"Nie można odczytać postępów kierowcy.", L"НЕ УДАЛОСЬ ПРОЧИТАТЬ ПРОГРЕСС ГОНЩИКА."},
 {L"New career. The first three challenges are available.", L"Neue Karriere. Die ersten drei Challenges sind verfügbar.", L"Nouvelle carrière. Les trois premiers défis sont disponibles.", L"Nuova carriera. Le prime tre sfide sono disponibili.", L"Nueva carrera. Los tres primeros desafíos están disponibles.", L"Nova carreira. Os três primeiros desafios estão disponíveis.", L"Nová kariéra. První tři výzvy jsou dostupné.", L"Nowa kariera. Dostępne są trzy pierwsze wyzwania.", L"Новая карьера. Доступны первые три испытания."},
 {L"Missing event. Reinstall Ford Challenge.", L"Rennen fehlt. Ford Challenge neu installieren.", L"Épreuve absente. Réinstallez Ford Challenge.", L"Scheda gara assente. Reinstalla Ford Challenge 0.8.40.", L"Falta la prueba. Reinstala Ford Challenge.", L"Falta a prova. Reinstala Ford Challenge.", L"Závod chybí. Přeinstaluj Ford Challenge.", L"Brak wyścigu. Zainstaluj Ford Challenge ponownie.", L"Гонка не найдена. Переустанови Ford Challenge."},
 {L"Victory! Car, mode and direction unlocked in Ford Collection.", L"Sieg! Auto, Modus und Richtung in Ford Collection freigeschaltet.", L"Victoire ! Véhicule, mode et sens débloqués dans Ford Collection.", L"Vittoria! Auto, modalità e verso ottenuti nella Collezione.", L"¡Victoria! Coche, modo y sentido desbloqueados en Ford Collection.", L"Vitória! Carro, modo e sentido disponíveis em Ford Collection.", L"Výhra! Vůz, režim a směr jsou dostupné ve Ford Collection.", L"Wygrana! Auto, tryb i kierunek dostępne w Ford Collection.", L"Победа! Машина, режим и направление открыты в Ford Collection."},
 {L"YOU WON A BADGE", L"ABZEICHEN GEWONNEN", L"VOUS AVEZ GAGNÉ UN ÉCUSSON", L"HAI VINTO LO SCUDETTO", L"HAS GANADO UNA INSIGNIA", L"GANHASTE UM EMBLEMA", L"ZÍSKÁVÁŠ ODZNAK", L"ZDOBYWASZ ODZNAKĘ", L"ВЫ ПОЛУЧИЛИ ЗНАЧОК"},
 {L"YOU WON A COMPETITION CUP", L"WETTBEWERBSPOKAL GEWONNEN", L"COUPE DE COMPÉTITION GAGNÉE", L"HAI VINTO UNA COPPA COMPETIZIONE", L"HAS GANADO UNA COPA DE COMPETICIÓN", L"GANHASTE UMA TAÇA DE COMPETIÇÃO", L"ZÍSKÁVÁŠ SOUTĚŽNÍ POHÁR", L"ZDOBYWASZ PUCHAR ZAWODÓW", L"ВЫ ВЫИГРАЛИ КУБОК СОРЕВНОВАНИЯ"},
 {L"YOU WON THE FORD CHALLENGE TROPHY", L"FORD CHALLENGE-POKAL GEWONNEN", L"TROPHÉE FORD CHALLENGE GAGNÉ", L"HAI VINTO IL TROFEO FORD CHALLENGE", L"HAS GANADO EL TROFEO FORD CHALLENGE", L"GANHASTE O TROFÉU FORD CHALLENGE", L"ZÍSKÁVÁŠ TROFEJ FORD CHALLENGE", L"ZDOBYWASZ TROFEUM FORD CHALLENGE", L"ВЫ ПОЛУЧИЛИ ТРОФЕЙ FORD CHALLENGE"},
};
static const wchar_t *fcText(const wchar_t *key){
 unsigned lang=fcLanguage();
 if(lang==3||!key)return key;
 for(unsigned i=0;i<ARRAYSIZE(fcLabels);i++)
  if(!wcscmp(fcLabels[i][3],key))return fcLabels[i][lang];
 return key;
}
static const wchar_t *fcUnit(int drivers,int n){
 unsigned lang=fcLanguage();
 if(n>=5||!n){
  if(lang==6)return drivers?L"soupeřů":L"kol";
  if(lang==7)return drivers?L"rywali":L"okrążeń";
  if(lang==8)return drivers?L"соперников":L"кругов";
 }
 return fcText(drivers?(n==1?L"avversario":L"avversari"):(n==1?L"giro":L"giri"));
}
