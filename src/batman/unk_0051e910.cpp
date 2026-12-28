#include "unk_0051e910_api.h"

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nupad.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "cd3dinput.h"
#include "inputremap.h"
#include <stddef.h>
#include <stdio.h>
#include <wbemidl.h>
#include <wchar.h>
#include <windows.h>

#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "pc/d3dCore.h"
#include "pcsettings.h"
#include "unk_0051e910_vars.h"
#include "../nu2api/nucore/nuapi_unk.h"

// The C++ overload <wchar.h> defines inline.
// SYNTHETIC: LEGOBATMAN 0x0051c690 wcsstr

// FUNCTION: LEGOBATMAN 0x0051c6a0
void Unk_0051c6a0(void) {}

// FUNCTION: LEGOBATMAN 0x0051c6b0
void Unk_0051c6b0(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0051c6c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0051c6e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c780
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c790
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// batman/, file unknown (between pcbatman.cpp and pcapi.cpp by link order).

#include <stddef.h>

i8 PcInputActionOrder[20];
// GLOBAL: LEGOBATMAN 0x00945f80
char *g_unk00945f80[56] = {"Hat Up",
                           "Hat Right",
                           "Hat Down",
                           "Hat Left",
                           "Button",
                           "Low",
                           "High",
                           "Analogue %d (%s)",
                           "X Axis",
                           "Y Axis",
                           "Z Axis",
                           "X Rotation",
                           "Y Rotation",
                           "Z Rotation",
                           "Left Stick Left",
                           "Left Stick Right",
                           "Left Stick Up",
                           "Left Stick Down",
                           "Right Stick Left",
                           "Right Stick Right",
                           "Right Stick Up",
                           "Right Stick Down",
                           "Button Y",
                           "Button B",
                           "Button A",
                           "Button X",
                           "Left Shoulder",
                           "Right Shoulder",
                           "Left Trigger",
                           "Right Trigger",
                           "Left Thumb Stick",
                           "Right Thumb Stick",
                           "Start",
                           "Back",
                           "Mouse X",
                           "Mouse Y",
                           "Mouse Z",
                           "Mouse Left",
                           "Mouse Up",
                           "Mouse Wheel Down",
                           "Mouse Right",
                           "Mouse Down",
                           "Mouse Wheel Up",
                           "Mouse Left Button",
                           "Mouse Right Button",
                           "Mouse Middle Button",
                           "Mouse Button %d",
                           "No Input",
                           "Controller Not Supported",
                           "Not Enough Buttons",
                           "You must configure these items",
                           "You must configure all items",
                           "POV Up",
                           "POV Right",
                           "POV Down",
                           "POV Left"};
// GLOBAL: LEGOBATMAN 0x00946060
char *g_unk00946060[56] = {
    "\343\203\217\343\203\203\343\203\210 \344\270\212",
    "\343\203\217\343\203\203\343\203\210 \345\217\263",
    "\343\203\217\343\203\203\343\203\210 \344\270\213",
    "\343\203\217\343\203\203\343\203\210 \345\267\246",
    "\343\203\234\343\202\277\343\203\263",
    "\344\275\216",
    "\351\253\230",
    "\343\202\242\343\203\212\343\203\255\343\202\260 %d (%s)",
    "X \350\273\270",
    "Y \350\273\270",
    "Z \350\273\270",
    "X \345\233\236\350\273\242",
    "Y \345\233\236\350\273\242",
    "Z \345\233\236\350\273\242",
    "\345\267\246\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\345\267\246",
    "\345\267\246\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\345\217\263",
    "\345\267\246\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\344\270\212",
    "\345\267\246\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\344\270\213",
    "\345\217\263\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\345\267\246",
    "\345\217\263\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\345\217\263",
    "\345\217\263\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\344\270\212",
    "\345\217\263\343\202\271\343\203\206\343\202\243\343\203\203\343\202\257 "
    "\344\270\213",
    "Y \343\203\234\343\202\277\343\203\263",
    "B \343\203\234\343\202\277\343\203\263",
    "A \343\203\234\343\202\277\343\203\263",
    "X \343\203\234\343\202\277\343\203\263",
    "LB",
    "RB",
    "\345\267\246 \343\203\210\343\203\252\343\202\254\343\203\274",
    "\345\217\263 \343\203\210\343\203\252\343\202\254\343\203\274",
    "\345\267\246 "
    "\350\246\252\346\214\207\343\202\271\343\203\206\343\202\243\343\203\203"
    "\343\202\257",
    "\345\217\263 "
    "\350\246\252\346\214\207\343\202\271\343\203\206\343\202\243\343\203\203"
    "\343\202\257",
    "START",
    "BACK",
    "\343\203\236\343\202\246\343\202\271 X",
    "\343\203\236\343\202\246\343\202\271 Y",
    "\343\203\236\343\202\246\343\202\271 Z",
    "\343\203\236\343\202\246\343\202\271 \345\267\246",
    "\343\203\236\343\202\246\343\202\271 \344\270\212",
    "\343\203\236\343\202\246\343\202\271 "
    "\343\203\233\343\202\244\343\203\274\343\203\253\344\270\213",
    "\343\203\236\343\202\246\343\202\271 \345\217\263",
    "\343\203\236\343\202\246\343\202\271 \344\270\213",
    "\343\203\236\343\202\246\343\202\271 "
    "\343\203\233\343\202\244\343\203\274\343\203\253\344\270\212",
    "\343\203\236\343\202\246\343\202\271 "
    "\345\267\246\343\203\234\343\202\277\343\203\263",
    "\343\203\236\343\202\246\343\202\271 "
    "\345\217\263\343\203\234\343\202\277\343\203\263",
    "\343\203\236\343\202\246\343\202\271 "
    "\344\270\255\345\244\256\343\203\234\343\202\277\343\203\263",
    "\343\203\236\343\202\246\343\202\271 \343\203\234\343\202\277\343\203\263 "
    "%d",
    "\345\205\245\345\212\233\343\201\252\343\201\227",
    "\343\202\263\343\203\263\343\203\210\343\203\255\343\203\274\343\203\251"
    "\343\203\274\343\201\214\343\202\265\343\203\235\343\203\274\343\203\210"
    "\343\201\225\343\202\214\343\201\246\343\201\204\343\201\276\343\201\233"
    "\343\202\223",
    "\343\203\234\343\202\277\343\203\263\343\201\214\350\266\263\343\202\212"
    "\343\201\276\343\201\233\343\202\223",
    "\343\201\223\343\202\214\343\202\211\343\201\256\351\240\205\347\233\256"
    "\343\202\222\350\250\255\345\256\232\343\201\231\343\202\213\345\277\205"
    "\350\246\201\343\201\214\343\201\202\343\202\212\343\201\276\343\201\231",
    "\343\201\231\343\201\271\343\201\246\343\201\256\351\240\205\347\233\256"
    "\343\202\222\350\250\255\345\256\232\343\201\231\343\202\213\345\277\205"
    "\350\246\201\343\201\214\343\201\202\343\202\212\343\201\276\343\201\231",
    "POV \344\270\212",
    "POV \345\217\263",
    "POV \344\270\213",
    "POV \345\267\246"};
// GLOBAL: LEGOBATMAN 0x00946140
char *g_unk00946140[56] = {"Navigatiepad Omhoog",
                           "Navigatiepad Rechts",
                           "Navigatiepad Omlaag",
                           "Navigatiepad Links",
                           "Knop",
                           "Laag",
                           "Hoog",
                           "Analoog %d (%s)",
                           "X As",
                           "Y As",
                           "Z As",
                           "X Rotatie",
                           "Y Rotatie",
                           "Z Rotatie",
                           "Linker Stick Links",
                           "Linker Stick Rechts",
                           "Linker Stick Omhoog",
                           "Linker Stick Omlaag",
                           "Rechter Stick Links",
                           "Rechter Stick Rechts",
                           "Rechter Stick Omhoog",
                           "Rechter Stick Omlaag",
                           "Knop Y",
                           "Knop B",
                           "Knop A",
                           "Knop X",
                           "Linker Schouder",
                           "Rechter Schouder",
                           "Linker Trekker",
                           "Rechter trekker",
                           "Linker joystick",
                           "Rechter joystick",
                           "Start",
                           "Terug",
                           "Muis X",
                           "Muis Y",
                           "Muis Z",
                           "Muis Left",
                           "Muis omhoog",
                           "Muiswiel omlaag",
                           "Muis rechts",
                           "Muis omlaag",
                           "Muiswiel omhoog",
                           "Linkermuisknop",
                           "Rechtermuisknop",
                           "Middelste muisknop",
                           "Muisknop N",
                           "Geen invoer",
                           "Controller niet ondersteund",
                           "Niet genoeg knoppen",
                           "Je moet deze knoppen configureren",
                           "Je moet alle knoppen configureren",
                           "Perspectief omhoog",
                           "Perspectief naar rechts",
                           "Perspectief omlaag",
                           "Perspectief naar links"};
// GLOBAL: LEGOBATMAN 0x00946220
char *g_unk00946220[56] = {"Hatteknapp opp",
                           "Hatteknapp h\303\270yre",
                           "Hatteknapp ned",
                           "Hatteknapp venstre",
                           "Knapp",
                           "Lav",
                           "H\303\270y",
                           "Analog %d (%s)",
                           "X-akse",
                           "Y-akse",
                           "Z-akse",
                           "X-rotasjon",
                           "Y-rotasjon",
                           "Z-rotasjon",
                           "Venstre styrespak venstre",
                           "Venstre styrespak h\303\270yre",
                           "Venstre styrespak opp",
                           "Venstre styrespak ned",
                           "H\303\270yre styrespak venstre",
                           "H\303\270yre styrespak h\303\270yre",
                           "H\303\270yre styrespak opp",
                           "H\303\270yre styrespak ned",
                           "Y-knapp",
                           "B-knapp",
                           "A-knapp",
                           "X-knapp",
                           "Venstre skulderknapp",
                           "H\303\270yre skulderknapp",
                           "Venstre avtrekker",
                           "H\303\270yre avtrekker",
                           "Venstre spak",
                           "H\303\270yre spak",
                           "Start",
                           "Tilbake",
                           "Mus X",
                           "Mus Y",
                           "Mus Z",
                           "Mus venstre",
                           "Mus opp",
                           "Musehjul ned",
                           "Mus h\303\270yre",
                           "Mus ned",
                           "Musehjul opp",
                           "Venstre museknapp",
                           "H\303\270yre museknapp",
                           "Midtre museknapp",
                           "Museknapp N",
                           "Ingen input",
                           "H\303\245ndkontrollen st\303\270ttes ikke",
                           "Ikke nok knapper",
                           "Du m\303\245 konfigurere disse",
                           "Du m\303\245 konfigurere alle",
                           "Syn opp",
                           "Syn h\303\270yre",
                           "Syn ned",
                           "Syn venstre"};
// GLOBAL: LEGOBATMAN 0x00946300
char *g_unk00946300[56] = {"Riktningsknapp Upp",
                           "Riktningsknapp H\303\266ger",
                           "Riktningsknapp Ner",
                           "Riktningsknapp V\303\244nster",
                           "Knapp",
                           "L\303\245g",
                           "H\303\266g",
                           "Analog %d (%s)",
                           "X-axel",
                           "Y-axel",
                           "Z-axel",
                           "X-rotation",
                           "Y-rotation",
                           "Z-rotation",
                           "V\303\244nster Spak V\303\244nster",
                           "V\303\244nster Spak H\303\266ger",
                           "V\303\244nster Spak Upp",
                           "V\303\244nster Spak Ner",
                           "H\303\266ger Spak V\303\244nster",
                           "H\303\266ger Spak H\303\266ger",
                           "H\303\266ger Spak Upp",
                           "H\303\266ger Spak Ner",
                           "Knapp Y",
                           "Knapp B",
                           "Knapp A",
                           "Knapp X",
                           "L-knapp",
                           "R-knapp",
                           "LT",
                           "H\303\266ger avtryckare",
                           "V\303\244nster styrspak",
                           "H\303\266ger styrspak",
                           "Start",
                           "Tillbaka",
                           "Mus X",
                           "Mus Y",
                           "Mus Z",
                           "Mus v\303\244nster",
                           "Mus upp",
                           "Mushjul ned",
                           "Mus h\303\266ger",
                           "Mus ned",
                           "Mushjul upp",
                           "V\303\244nster musknapp",
                           "H\303\266ger musknapp",
                           "Mittersta musknappen",
                           "Musknapp N",
                           "Ingen inmatning",
                           "Handkontrollen st\303\266ds inte",
                           "F\303\266r f\303\245 knappar",
                           "Du m\303\245ste konfigurera dessa alternativ",
                           "Du m\303\245ste konfigurera alla alternativ",
                           "Synvinkel upp",
                           "Synvinkel h\303\266ger",
                           "Synvinkel ned",
                           "Synvinkel v\303\244nster"};
// GLOBAL: LEGOBATMAN 0x009463e0
char *g_unk009463e0[56] = {
    "Hattu yl\303\266s",
    "Hattu oikea",
    "Hattu alas",
    "Hattu vasen",
    "N\303\244pp\303\244in",
    "Matala",
    "Korkea",
    "Analoginen %d (%s)",
    "X-akseli",
    "Y-akseli",
    "Z-akseli",
    "X-rotaatio",
    "Y-rotaatio",
    "Z-rotaatio",
    "Vasen sauva vasen",
    "Vasen sauva oikea",
    "Vasen sauva yl\303\266s",
    "Vasen sauva alas",
    "Oikea sauva vasen",
    "Oikea sauva oikea",
    "Oikea sauva yl\303\266s",
    "Oikea sauva alas",
    "N\303\244pp\303\244in Y",
    "N\303\244pp\303\244in B",
    "N\303\244pp\303\244in A",
    "N\303\244pp\303\244in X",
    "Vasen olkan\303\244pp\303\244in",
    "Oikea olkan\303\244pp\303\244in",
    "Vasen liipaisin",
    "Oikea sauva",
    "Vasen peukalosauva",
    "Oikea peukalosauva",
    "Aloita",
    "Takaisin",
    "Hiiren X-akseli",
    "Hiiren Y-akseli",
    "Hiiren Z-akseli",
    "Hiiri vasemmalle",
    "Hiiri yl\303\266s",
    "Hiiren rulla alas",
    "Hiiri oikealle",
    "Hiiri alas",
    "Hiiren rulla yl\303\266s",
    "Hiiren vasen painike",
    "Hiiren oikea painike",
    "Hiiren rullapainike",
    "Hiiren painike N",
    "Ei sy\303\266tett\303\244",
    "Ohjainta ei tueta",
    "Ei tarpeeksi painikkeita",
    "N\303\244m\303\244 kohteet on m\303\244\303\244ritett\303\244v\303\244",
    "Kaikki kohteet on m\303\244\303\244ritett\303\244v\303\244",
    "Kuva yl\303\266s",
    "Kuva oikealle",
    "Kuva alas",
    "Kuva vasemmalle"};
// GLOBAL: LEGOBATMAN 0x009464c0
char *g_unk009464c0[56] = {"Direc. p/ cima",
                           "Direc. p/ direita",
                           "Direc. p/ baixo",
                           "Direc. p/ esq.",
                           "Bot\303\243o",
                           "Baixa",
                           "Alto",
                           "Anal\303\263gico %d (%s)",
                           "X",
                           "Y",
                           "Z",
                           "Rota\303\247\303\243o X",
                           "Rota\303\247\303\243o Y",
                           "Rota\303\247\303\243o Z",
                           "Deixe o direc. p/ esq.",
                           "Deixe o direc. p/ dir.",
                           "Deixe o direc. p/ cima",
                           "Deixe o direc. p/ baixo",
                           "Direc. dir. p/ esq",
                           "Direc. dir. p/ dir.",
                           "Direc. dir. p/ cima",
                           "Direc. dir. p/ baixo",
                           "Bot\303\243o Y",
                           "Bot\303\243o B",
                           "Bot\303\243o A",
                           "Bot\303\243o X",
                           "Gatilho Inf. Esq.",
                           "Gatilho Inf. Dir.",
                           "Gatilho Inf. Esq.",
                           "Gatilho direito",
                           "Direcional esquerdo",
                           "Direcional direito",
                           "Iniciar",
                           "Voltar",
                           "X Mouse",
                           "Y Mouse",
                           "Z Mouse",
                           "Mouse para a esquerda",
                           "Mouse para cima",
                           "Mouse roda para baixo",
                           "Mouse para a direita",
                           "Mouse para baixo",
                           "Mouse roda para cima",
                           "Mouse bot\303\243o esquerdo",
                           "Mouse bot\303\243o direito",
                           "Mouse bot\303\243o do meio",
                           "Mouse bot\303\243o N",
                           "Sem entrada",
                           "Controle sem suporte",
                           "N\303\243o h\303\241 bot\303\265es suficientes",
                           "Voc\303\252 deve configurar os seguintes itens",
                           "Voc\303\252 deve configurar todos os itens",
                           "Ponto de vista para cima",
                           "Ponto de vista para a direita",
                           "Ponto de vista para baixo",
                           "Ponto de vista para a esquerda"};
// GLOBAL: LEGOBATMAN 0x009465a0
char *g_unk009465a0[56] = {"BMD Haut",
                           "BMD Droite",
                           "BMD Bas",
                           "BMD Gauche",
                           "Touche",
                           "Basse",
                           "Haute",
                           "%d (%s) analogique",
                           "Axe X",
                           "Axe Y",
                           "Axe Z",
                           "Rotation X",
                           "Rotation Y",
                           "Rotation Z",
                           "Stick analogique gauche - Gauche",
                           "Stick analogique gauche - Droite",
                           "Stick analogique gauche - Haut",
                           "Stick analogique gauche - Bas",
                           "Stick analogique droit - Gauche",
                           "Stick analogique droit - Droite",
                           "Stick analogique droit - Haut",
                           "Stick analogique droit - Bas",
                           "Touche Y",
                           "Touche B",
                           "Touche A",
                           "Touche X",
                           "G\303\242chette haute gauche",
                           "G\303\242chette haute droite",
                           "G\303\242chette gauche",
                           "G\303\242chette droite",
                           "Stick analogique gauche",
                           "Stick analogique droit",
                           "Touche START",
                           "Retour",
                           "Souris X",
                           "Souris Y",
                           "Souris Z",
                           "Souris vers la gauche",
                           "Souris vers le haut",
                           "Molette souris vers le bas",
                           "Souris vers la droite",
                           "Souris vers le bas",
                           "Molette souris vers le haut",
                           "Bouton souris gauche",
                           "Bouton souris droit",
                           "Bouton souris milieu",
                           "Souris bouton N",
                           "Aucune touche saisie",
                           "Manette non pris en charge",
                           "Pas assez de boutons",
                           "Vous devez configurer ces touches",
                           "Vous devez configurer toutes les touches",
                           "Cam\303\251ra Haut",
                           "Cam\303\251ra Droite",
                           "Cam\303\251ra Bas",
                           "Cam\303\251ra Gauche"};
// GLOBAL: LEGOBATMAN 0x00946680
char *g_unk00946680[56] = {"Tasto direzionale su",
                           "Tasto direzionale destra",
                           "Tasto direzionale gi\303\271",
                           "Tasto direzionale sinistra",
                           "Pulsante",
                           "Bassa",
                           "Alta",
                           "Analogue %d (%s)",
                           "Asse X",
                           "Asse Y",
                           "Asse Z",
                           "Rotazione X",
                           "Rotazione Y",
                           "Rotazione Z",
                           "Levetta sinistra a sinistra",
                           "Levetta sinistra a destra",
                           "Levetta sinistra in su",
                           "Levetta sinistra in gi\303\271",
                           "Levetta destra a sinistra",
                           "Levetta destra a destra",
                           "Levetta destra in su",
                           "Levetta destra in gi\303\271",
                           "Pulsante Y",
                           "Pulsante B",
                           "Pulsante A",
                           "Pulsante X",
                           "Pulsante dorsale sinistro",
                           "Pulsante dorsale destro",
                           "Grilletto sinistro",
                           "Grilletto destro",
                           "Pulsante levetta sinistro",
                           "Pulsante levetta destro",
                           "Start",
                           "Indietro",
                           "Mouse X",
                           "Mouse Y",
                           "Mouse Z",
                           "Mouse a sinistra",
                           "Mouse su",
                           "Rotella del mouse gi\303\271",
                           "Mouse a destra",
                           "Mouse gi\303\271",
                           "Rotella del mouse su",
                           "Tasto sinistro del mouse",
                           "Tasto destro del mouse",
                           "Tasto centrale del mouse",
                           "Tasto N del mouse",
                           "Nessun Input",
                           "Controller non supportato",
                           "Non ci sono abbastanza tasti",
                           "Devi configurare queste voci",
                           "Devi configurare tutte le voci",
                           "Pdv su",
                           "Pdv destra",
                           "Pdv gi\303\271",
                           "Pdv sinistra"};
// GLOBAL: LEGOBATMAN 0x00946760
char *g_unk00946760[56] = {"Steuerkreuz oben",
                           "Steuerkreuz rechts",
                           "Steuerkreuz unten",
                           "Steuerkreuz links",
                           "Taste",
                           "Niedrig",
                           "Hoch",
                           "Analog %d (%s)",
                           "X-Achse",
                           "Y-Achse",
                           "Z-Achse",
                           "X-Rotation",
                           "Y-Rotation",
                           "Z-Rotation",
                           "Linker Stick links",
                           "Linker Stick rechts",
                           "Linker Stick oben",
                           "Linker Stick unten",
                           "Rechter Stick links",
                           "Rechter Stick rechts",
                           "Rechter Stick oben",
                           "Rechter Stick unten",
                           "Y-Taste",
                           "B-Taste",
                           "A-Taste",
                           "X-Taste",
                           "Linke Schultertaste",
                           "Rechte Schultertaste",
                           "Linker Schalter",
                           "Rechter Schalter",
                           "Linker Stick",
                           "Rechter Stick",
                           "Start",
                           "Zur\303\274ck",
                           "Maus X",
                           "Maus Y",
                           "Maus Z",
                           "Maus Links",
                           "Maus Oben",
                           "Mausrad Unten",
                           "Maus Rechts",
                           "Maus Unten",
                           "Mausrad Oben",
                           "Linke Maustaste",
                           "Rechte Maustaste",
                           "Mittlere Maustaste",
                           "Maustaste N",
                           "Keine Eingabe",
                           "Kontroller nicht unterst\303\274tzt",
                           "Nicht gen\303\274gend Tasten",
                           "Du musst alle Eintr\303\244ge konfigurieren",
                           "You must configure all items",
                           "Ansicht Oben",
                           "Ansicht Rechts",
                           "Ansicht Unten",
                           "Ansicht Links"};
// GLOBAL: LEGOBATMAN 0x00946840
char *g_unk00946840[56] = {"Mando de direcci\303\263n arriba",
                           "Mando de direcci\303\263n derecha",
                           "Mando de direcci\303\263n abajo",
                           "Mando de direcci\303\263n izquierda",
                           "Bot\303\263n",
                           "Baja",
                           "Alto",
                           "%d (%s) anal\303\263gico",
                           "Eje X",
                           "Eje Y",
                           "Eje Z",
                           "Rotaci\303\263n X",
                           "Rotaci\303\263n Y",
                           "Rotaci\303\263n Z",
                           "Stick izquierdo a la izquierda",
                           "Stick izquierdo a la derecha",
                           "Stick izquierdo arriba",
                           "Stick izquierdo abajo",
                           "Stick derecho a la izquierda",
                           "Stick derecho a la derecha",
                           "Stick derecho arriba",
                           "Stick derecho abajo",
                           "Bot\303\263n Y",
                           "Bot\303\263n B",
                           "Bot\303\263n A",
                           "Bot\303\263n X",
                           "Gatillo superior izquierdo",
                           "Gatillo superior derecho",
                           "Gatillo inferior izquierdo",
                           "Gatillo inferior derecho",
                           "Stick izquierdo",
                           "Stick derecho",
                           "Bot\303\263n START",
                           "Volver",
                           "Rat\303\263n X",
                           "Rat\303\263n Y",
                           "Rat\303\263n Z",
                           "Rat\303\263n a la izquierda",
                           "Rat\303\263n hacia arriba",
                           "Rueda del rat\303\263n hacia abajo",
                           "Rat\303\263n a la derecha",
                           "Rat\303\263n hacia abajo",
                           "Rueda del rat\303\263n hacia arriba",
                           "Bot\303\263n izquierdo del rat\303\263n",
                           "Bot\303\263n derecho del rat\303\263n",
                           "Bot\303\263n central del rat\303\263n",
                           "Bot\303\263n rat\303\263n N",
                           "Vac\303\255o",
                           "Mando no compatible",
                           "No hay botones suficientes",
                           "Tienes que configurar estos elementos",
                           "Tienes que configurar todos los elementos",
                           "Vista arriba",
                           "Vista derecha",
                           "Vista abajo",
                           "Vista izquierda"};
// GLOBAL: LEGOBATMAN 0x00946920
char *g_unk00946920[56] = {"Hat-switch Op",
                           "Hat-switch h\303\270jre",
                           "Hat-switch ned",
                           "Hat-switch venstre",
                           "knap",
                           "Lav",
                           "H\303\270j",
                           "Analog %d (%s)",
                           "X-aksen",
                           "Y-aksen",
                           "Z-aksen",
                           "Rot\303\251r X ",
                           "Rot\303\251r Y",
                           "Rot\303\251r Z",
                           "venstre styrepind venstre",
                           "Venstre Styrepind H\303\270jre",
                           "Venstre Styrepind Op",
                           "Venstre Styrepind Ned",
                           "H\303\270jre Styrepind Venstre",
                           "H\303\270jre Styrepind H\303\270jre",
                           "H\303\270jre Styrepind Op",
                           "H\303\270jre Styrepind Ned",
                           "Knap Y",
                           "Knap B",
                           "Knap A",
                           "Knap X",
                           "Venstre skulderknap",
                           "H\303\270jre skulderknap",
                           "Venstre udl\303\270ser",
                           "H\303\270jre skulderknap",
                           "Venstre styrepind",
                           "H\303\270jre styrepind",
                           "Start",
                           "Tilbage",
                           "\tMus X",
                           "Mus Y",
                           "Mus Z",
                           "Mus venstre",
                           "Mus op",
                           "Mushjul ned",
                           "Mus h\303\270jre",
                           "Mus ned",
                           "Mushjul op",
                           "Venstre museknap",
                           "H\303\270jre museknap",
                           "Midterste museknap",
                           "Museknap N",
                           "Ingen input",
                           "Controller ikke underst\303\270ttet",
                           "Ikke nok knapper",
                           "Du skal konfigurere disse genstande",
                           "Du skal konfigurere alle genstande",
                           "POV op",
                           "POV h\303\270jre",
                           "POV ned",
                           "POV venstre"};
// GLOBAL: LEGOBATMAN 0x00946a00
char *g_unk00946a00[56] = {
    "Kapturek w g\303\263r\304\231",
    "Kapturek w prawo",
    "Kapturek w d\303\263\305\202",
    "Kapturek w lewo",
    "Przycisk",
    "Niska",
    "Wysoka",
    "Analogowy (%s) %d",
    "O\305\233 X",
    "O\305\233 Y",
    "O\305\233 Z",
    "Obr\303\263t w osi X",
    "Obr\303\263t w osi Y",
    "Obr\303\263t w osi Z",
    "Lewy dr\304\205\305\274ek w lewo",
    "Lewy dr\304\205\305\274ek w prawo",
    "Lewy dr\304\205\305\274ek w g\303\263r\304\231",
    "Lewy dr\304\205\305\274ek w d\303\263\305\202",
    "Prawy dr\304\205\305\274ek w lewo",
    "Prawy dr\304\205\305\274ek w prawo",
    "Prawy dr\304\205\305\274ek w g\303\263r\304\231",
    "Prawy dr\304\205\305\274ek w d\303\263\305\202",
    "Przycisk Y",
    "Przycisk B",
    "Przycisk A",
    "Przycisk X",
    "Lewy przycisk przedni",
    "Prawy przycisk przedni",
    "Lewy spust",
    "Prawy spust",
    "Lewy dr\304\205\305\274ek",
    "Prawy dr\304\205\305\274ek",
    "Start",
    "Wr\303\263\304\207",
    "Myszka X",
    "Myszka Y",
    "Myszka Z",
    "Myszka w lewo",
    "Myszka w g\303\263r\304\231",
    "K\303\263\305\202ko myszki w d\303\263\305\202",
    "Myszka w g\303\263r\304\231",
    "Myszka w d\303\263\305\202",
    "K\303\263\305\202ko myszki w g\303\263r\304\231",
    "Lewy przycisk myszki",
    "Prawy przycisk myszki",
    "\305\232rodkowy przycisk myszki",
    "Myszka - przycisk N",
    "Brak wej\305\233cia",
    "Kontroler nie obs\305\202ugiwany",
    "Za ma\305\202o przycisk\303\263w",
    "Nale\305\274y skonfigurowa\304\207 te pozycje",
    "Nale\305\274y skonfigurowa\304\207 wszystkie pozycje",
    "Widok w g\303\263r\304\231",
    "Widok w prawo",
    "Widok w d\303\263\305\202",
    "Widok w lewo"};
char *g_unk00946ae0[56] = {
    "\320\222\320\262\320\265\321\200\321\205",
    "\320\222\320\277\321\200\320\260\320\262\320\276",
    "\320\222\320\275\320\270\320\267",
    "\320\222\320\273\320\265\320\262\320\276",
    "\320\232\320\275\320\276\320\277\320\272\320\260",
    "\320\235\320\270\320\267\320\272\320\276\320\265",
    "\320\222\321\213\321\201\320\276\320\272\320\276\320\265",
    "\320\220\320\275\320\260\320\273\320\276\320\263\320\276\320\262\321\213"
    "\320\271 %d (%s)",
    "\320\236\321\201\321\214 X",
    "\320\236\321\201\321\214 Y",
    "\320\236\321\201\321\214 Z",
    "\320\222\321\200\320\260\321\211\320\265\320\275\320\270\320\265 "
    "\320\277\320\276 X",
    "\320\222\321\200\320\260\321\211\320\265\320\275\320\270\320\265 "
    "\320\277\320\276 Y",
    "\320\222\321\200\320\260\321\211\320\265\320\275\320\270\320\265 "
    "\320\277\320\276 Z",
    "\320\222\320\273\320\265\320\262\320\276 "
    "(\320\273\320\265\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\277\321\200\320\260\320\262\320\276 "
    "(\320\273\320\265\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\262\320\265\321\200\321\205 "
    "(\320\273\320\265\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\275\320\270\320\267 "
    "(\320\273\320\265\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\273\320\265\320\262\320\276 "
    "(\320\277\321\200\320\260\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\277\321\200\320\260\320\262\320\276 "
    "(\320\277\321\200\320\260\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\262\320\265\321\200\321\205 "
    "(\320\277\321\200\320\260\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\222\320\275\320\270\320\267 "
    "(\320\277\321\200\320\260\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272)",
    "\320\232\320\275\320\276\320\277\320\272\320\260 Y",
    "\320\232\320\275\320\276\320\277\320\272\320\260 B",
    "\320\232\320\275\320\276\320\277\320\272\320\260 A",
    "\320\232\320\275\320\276\320\277\320\272\320\260 X",
    "\320\233\320\265\320\262\321\213\320\271 "
    "\321\202\321\200\320\270\320\263\320\263\320\265\321\200",
    "\320\237\321\200\320\260\320\262\321\213\320\271 "
    "\321\202\321\200\320\270\320\263\320\263\320\265\321\200",
    "\320\233\320\265\320\262\321\213\320\271 "
    "\320\272\321\203\321\200\320\276\320\272",
    "\320\237\321\200\320\260\320\262\321\213\320\271 "
    "\320\272\321\203\321\200\320\276\320\272",
    "\320\233\320\265\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272",
    "\320\237\321\200\320\260\320\262\321\213\320\271 "
    "\320\264\320\266\320\276\320\271\321\201\321\202\320\270\320\272",
    "\320\241\321\202\320\260\321\200\321\202",
    "\320\235\320\260\320\267\320\260\320\264",
    "\320\234\321\213\321\210\321\214 (\320\276\321\201\321\214 X)",
    "\320\234\321\213\321\210\321\214 (\320\276\321\201\321\214 Y)",
    "\320\234\321\213\321\210\321\214 (\320\276\321\201\321\214 Z)",
    "\320\234\321\213\321\210\321\214 \320\262\320\273\320\265\320\262\320\276",
    "\320\234\321\213\321\210\321\214 \320\262\320\262\320\265\321\200\321\205",
    "\320\232\320\276\320\273\320\265\321\201\320\276 "
    "\320\274\321\213\321\210\320\270 \320\262\320\275\320\270\320\267",
    "\320\234\321\213\321\210\321\214 "
    "\320\262\320\277\321\200\320\260\320\262\320\276",
    "\320\234\321\213\321\210\321\214 \320\262\320\275\320\270\320\267",
    "\320\232\320\276\320\273\320\265\321\201\320\276 "
    "\320\274\321\213\321\210\320\270 \320\262\320\262\320\265\321\200\321\205",
    "\320\233\320\265\320\262\320\260\321\217 "
    "\320\272\320\275\320\276\320\277\320\272\320\260 "
    "\320\274\321\213\321\210\320\270",
    "\320\237\321\200\320\260\320\262\320\260\321\217 "
    "\320\272\320\275\320\276\320\277\320\272\320\260 "
    "\320\274\321\213\321\210\320\270",
    "\320\241\321\200\320\265\320\264\320\275\321\217\321\217 "
    "\320\272\320\275\320\276\320\277\320\272\320\260 "
    "\320\274\321\213\321\210\320\270",
    "\320\232\320\275\320\276\320\277\320\272\320\260 "
    "\320\274\321\213\321\210\320\270 N",
    "\320\235\320\265\321\202 "
    "\321\203\321\201\321\202\321\200\320\276\320\271\321\201\321\202\320\262"
    "\320\260 \320\262\320\262\320\276\320\264\320\260",
    "\320\232\320\276\320\275\321\202\321\200\320\276\320\273\320\273\320\265"
    "\321\200 \320\275\320\265 "
    "\320\277\320\276\320\264\320\264\320\265\321\200\320\266\320\270\320\262"
    "\320\260\320\265\321\202\321\201\321\217",
    "\320\235\320\265\320\264\320\276\321\201\321\202\320\260\321\202\320\276"
    "\321\207\320\275\320\276 \320\272\320\275\320\276\320\277\320\276\320\272",
    "\320\235\320\265\320\276\320\261\321\205\320\276\320\264\320\270\320\274"
    "\320\276 \320\267\320\260\320\264\320\260\321\202\321\214 "
    "\321\215\321\202\320\270 "
    "\320\275\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270",
    "\320\235\320\265\320\276\320\261\321\205\320\276\320\264\320\270\320\274"
    "\320\276 \320\267\320\260\320\264\320\260\321\202\321\214 "
    "\320\262\321\201\320\265 "
    "\320\275\320\260\321\201\321\202\321\200\320\276\320\271\320\272\320\270",
    "\320\236\320\261\320\267\320\276\321\200 "
    "\320\262\320\262\320\265\321\200\321\205",
    "\320\236\320\261\320\267\320\276\321\200 "
    "\320\262\320\277\321\200\320\260\320\262\320\276",
    "\320\236\320\261\320\267\320\276\321\200 \320\262\320\275\320\270\320\267",
    "\320\236\320\261\320\267\320\276\321\200 "
    "\320\262\320\273\320\265\320\262\320\276"};
// GLOBAL: LEGOBATMAN 0x00946bc0
char *g_unk00946bc0[56] = {
    "Sm\304\233r. k\305\231\303\255\305\276 nahoru",
    "Sm\304\233r. k\305\231\303\255\305\276 vpravo",
    "Sm\304\233r. k\305\231\303\255\305\276 dol\305\257",
    "Sm\304\233r. k\305\231\303\255\305\276 vlevo",
    "Tla\304\215\303\255tko",
    "Ni\305\276\305\241\303\255",
    "Vy\305\241\305\241\303\255",
    "Analog %d (%s)",
    "Osa X",
    "Osa Y",
    "Osa Z",
    "Rotace X",
    "Rotace Y",
    "Rotace Z",
    "Lev\303\241 p\303\241\304\215ka vlevo",
    "Lev\303\241 p\303\241\304\215ka vpravo",
    "Lev\303\241 p\303\241\304\215ka nahoru",
    "Lev\303\241 p\303\241\304\215ka dol\305\257",
    "Prav\303\241 p\303\241\304\215ka vlevo",
    "Prav\303\241 p\303\241\304\215ka vpravo",
    "Prav\303\241 p\303\241\304\215ka nahoru",
    "Prav\303\241 p\303\241\304\215ka dol\305\257",
    "Tla\304\215\303\255tko Y",
    "Tla\304\215\303\255tko B",
    "Tla\304\215\303\255tko A",
    "Tla\304\215\303\255tko X",
    "Lev\303\251 bo\304\215n\303\255 tla\304\215\303\255tko",
    "Prav\303\251 bo\304\215n\303\255 tla\304\215\303\255tko",
    "Lev\303\241 spou\305\241\305\245",
    "Prav\303\241 spou\305\241\305\245",
    "Lev\303\241 p\303\241\304\215ka",
    "Prav\303\241 p\303\241\304\215ka",
    "Start",
    "Zp\304\233t",
    "Ose X",
    "Osa Y",
    "Osa Z",
    "Pohyb my\305\241\303\255 vlevo",
    "Pohyb my\305\241\303\255 nahoru",
    "Kole\304\215ko my\305\241i dol\305\257",
    "Pohyb my\305\241\303\255 vpravo",
    "Pohyb my\305\241\303\255 dol\305\257",
    "Kole\304\215ko my\305\241i nahoru",
    "Lev\303\251 tla\304\215\303\255tko my\305\241i",
    "Prav\303\251 tla\304\215\303\255tko my\305\241i",
    "St\305\231edn\303\255 tla\304\215\303\255tko my\305\241i",
    "Tla\304\215\303\255tko my\305\241i A",
    "\305\275\303\241dn\303\275 vstup",
    "Ovlada\304\215 nen\303\255 podporov\303\241n",
    "Nedostatek tla\304\215\303\255tek",
    "Mus\303\255\305\241 konfigurovat tyto polo\305\276ky",
    "Mus\303\255\305\241 konfigurovat v\305\241echny polo\305\276ky",
    "POV nahoru",
    "POV vpravo",
    "POV dol\305\257",
    "POV vlevo"};
// GLOBAL: LEGOBATMAN 0x00946ca0
char *g_unk00946ca0[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "Minus",
                            "Equals",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "[",
                            "]",
                            "Enter",
                            "L. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "Semicolon",
                            "Apostrophe",
                            "Grave",
                            "L. Shift",
                            "#",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Comma",
                            "Stop",
                            "For. Slash",
                            "R. Shift",
                            "Num. *",
                            "L. Alt",
                            "Space",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Point",
                            "",
                            "",
                            "\\",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "R. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. COMMA",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "R. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Up",
                            "Pg. Up",
                            "",
                            "Left",
                            "",
                            "Right",
                            "",
                            "End",
                            "Down",
                            "Pg. Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "L. Win",
                            "R. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00947058
char *g_unk00947058[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "Minus",
                            "Equals",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "[",
                            "]",
                            "Enter",
                            "L. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "Semicolon",
                            "Apostrophe",
                            "Grave",
                            "L. Shift",
                            "\\",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Comma",
                            "Stop",
                            "For. Slash",
                            "R. Shift",
                            "Num. *",
                            "L. Alt",
                            "Space",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Stop",
                            "",
                            "",
                            "Oem_102",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "R. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Comma",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "R. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Up",
                            "Pg. Up",
                            "",
                            "Left",
                            "",
                            "Right",
                            "",
                            "End",
                            "Down",
                            "Pg. Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "L. Win",
                            "R. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00947410
char *g_unk00947410[238] = {
    "(empty)",
    "Esc",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "0",
    "Minus",
    "Equals",
    "Backspace",
    "Tab",
    "Q",
    "W",
    "E",
    "R",
    "T",
    "Y",
    "U",
    "I",
    "O",
    "P",
    "[",
    "]",
    "Enter",
    "\345\267\246 Ctrl",
    "A",
    "S",
    "D",
    "F",
    "G",
    "H",
    "J",
    "K",
    "L",
    "\343\202\273\343\203\237\343\202\263\343\203\255\343\203\263("
    "\357\274\233)",
    "\343\202\242\343\203\235\343\202\271\343\203\210\343\203\255\343\203\225"
    "\343\202\243(')",
    "\343\202\260\343\203\254\343\202\244\343\203\264(`)",
    "\345\267\246 Shift",
    "\\",
    "Z",
    "X",
    "C",
    "V",
    "B",
    "N",
    "M",
    "\343\202\253\343\203\263\343\203\236(,)",
    "\343\203\224\343\203\252\343\202\252\343\203\211(.)",
    "\343\203\225\343\202\251\343\203\257\343\203\274\343\203\211\343\202\271"
    "\343\203\251\343\203\203\343\202\267\343\203\245(/)",
    "\345\217\263 Shift",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 *",
    "\345\267\246 Alt",
    "\343\202\271\343\203\232\343\203\274\343\202\271",
    "Caps Lock",
    "F1",
    "F2",
    "F3",
    "F4",
    "F5",
    "F6",
    "F7",
    "F8",
    "F9",
    "F10",
    "Num Lock",
    "Scroll Lock",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 7",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 8",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 9",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 -",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 4",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 5",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 6",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 +",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 1",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 2",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 3",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 0",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 .",
    "",
    "",
    "Oem_102",
    "F11",
    "F12",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "F13",
    "F14",
    "F15",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "KANA",
    "",
    "",
    "ABNT_C1",
    "",
    "",
    "",
    "",
    "",
    "CONVERT",
    "",
    "NOCONVERT",
    "",
    "YEN",
    "ABNT_C2",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "Num. =",
    "",
    "",
    "PREVTRACK",
    "AT",
    "COLON",
    "UNDERLINE",
    "KANJI",
    "STOP",
    "AX",
    "UNLABELED",
    "",
    "NEXTTRACK",
    "",
    "",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 Enter",
    "\345\217\263 Ctrl",
    "",
    "",
    "MUTE",
    "CALC",
    "PLAY",
    "",
    "MEDIASTOP",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "VOLDOWN",
    "",
    "VOLUP",
    "",
    "WEBHOME",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 ,",
    "",
    "\343\203\206\343\203\263\343\202\255\343\203\274\343\201\256 /",
    "",
    "SysRq",
    "\345\217\263 Alt",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "Pause",
    "",
    "Home",
    "\344\270\212\347\237\242\345\215\260",
    "Page Up",
    "",
    "\345\267\246\347\237\242\345\215\260",
    "",
    "\345\217\263\347\237\242\345\215\260",
    "",
    "End",
    "\344\270\213\347\237\242\345\215\260",
    "Page Down",
    "Insert",
    "Delete",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "\345\267\246 "
    "\343\202\246\343\202\243\343\203\263\343\203\211\343\202\246\343\202\272",
    "\345\217\263 "
    "\343\202\246\343\202\243\343\203\263\343\203\211\343\202\246\343\202\272",
    "\343\202\242\343\203\227\343\203\252\343\202\261\343\203\274\343\202\267"
    "\343\203\247\343\203\263",
    "POWER",
    "SLEEP",
    "",
    "",
    "",
    "WAKE",
    "",
    "WEBSEARCH",
    "WEBFAVORITES",
    "WEBREFRESH",
    "WEBSTOP",
    "WEBFORWARD",
    "WEBBACK",
    "MYCOMPUTER",
    "MAIL",
    "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x009477c8
char *g_unk009477c8[238] = {"(EMPTY)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "M\303\255nus",
                            "Rovn\303\241 Se",
                            "Backspace",
                            "Tabul\303\241tor",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Z",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\232",
                            "P.Z\303\241vorka",
                            "Enter",
                            "L.Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\305\256",
                            "Apostrof",
                            "Vlnovka",
                            "L.Shift",
                            "Uvozovky",
                            "Y",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "\304\214\303\241rka",
                            "Te\304\215ka",
                            "Lom\303\255tko",
                            "P.Shift",
                            "Kr\303\241t",
                            "L.Alt",
                            "Mezern\303\255k",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num.7",
                            "Num.8",
                            "Num.9",
                            "Num.-",
                            "Num.4",
                            "Num.5",
                            "Num.6",
                            "Num.+",
                            "Num.1",
                            "Num.2",
                            "Num.3",
                            "Num.0",
                            "Num .",
                            "",
                            "",
                            "\\",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num.Rovn\303\241 Se",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num.Enter",
                            "P.Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Comma",
                            "",
                            "Num./",
                            "",
                            "SysRq",
                            "P.Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Nahoru",
                            "Pg Up",
                            "",
                            "Vlevo",
                            "",
                            "Vpravo",
                            "",
                            "End",
                            "Dol\305\257",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "L.Win",
                            "P.Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00947b80
char *g_unk00947b80[222] = {"(empty)",
                            "Echap",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            ")",
                            "Egal",
                            "Retour",
                            "Tabulation",
                            "A",
                            "Z",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "^",
                            "|",
                            "Entr\303\251e",
                            "Ctrl G",
                            "Q",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "M",
                            "\303\231",
                            "\302\262",
                            "Maj G",
                            "*",
                            "W",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "Virgule",
                            "Point Virgule",
                            "Deux Points",
                            "Point D'Exclamation",
                            "Maj D",
                            "Pav. Num. *",
                            "Alt G",
                            "Espace",
                            "Verr Maj",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Verr Num",
                            "Arr\303\252t D\303\251fil",
                            "Pav. Num. 7",
                            "Pav. Num. 8",
                            "Pav. Num. 9",
                            "Pav. Num. -",
                            "Pav. Num. 4",
                            "Pav. Num. 5",
                            "Pav. Num. 6",
                            "Pav. Num. +",
                            "Pav. Num. 1",
                            "Pav. Num. 2",
                            "Pav. Num. 3",
                            "Pav. Num. 0",
                            "Pav. Num. Point",
                            "",
                            "",
                            "{",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pav. Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "%",
                            "M",
                            "\260",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Pav. Num. Entr\303\251e",
                            "Ctrl D",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "www",
                            "Pav. Num. Virgule",
                            "",
                            "Pav. Num. /",
                            "",
                            "Impr \303\211cran Syst",
                            "Alt D",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Origine",
                            "Haut",
                            "Page Pr\303\250c.",
                            "",
                            "Gauche",
                            "",
                            "Droite",
                            "",
                            "Fin",
                            "Bas",
                            "Page Suiv.",
                            "Inser",
                            "Suppr",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Windows G",
                            "Windows D",
                            "APPS"};
// GLOBAL: LEGOBATMAN 0x00947ef8
char *g_unk00947ef8[222] = {"(EMPTY)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "APOSTROFO",
                            "\303\254",
                            "Indietro",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\250",
                            "+",
                            "Invio",
                            "Ctrl Sin.",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\262",
                            "\303\240",
                            "\\",
                            "Shift Sin.",
                            "\303\271",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Virgola",
                            "Punto",
                            "-",
                            "Shift Des.",
                            "Tastnum *",
                            "Alt Sin.",
                            "Spazio",
                            "BLOC MAIUSC",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Bloc Num",
                            "Blocca Scorr",
                            "Tastnum 7",
                            "Tastnum 8",
                            "Tastnum 9",
                            "Tastnum -",
                            "Tastnum 4",
                            "Tastnum 5",
                            "Tastnum 6",
                            "Tastnum +",
                            "Tastnum 1",
                            "Tastnum 2",
                            "Tastnum 3",
                            "Tastnum 0",
                            "Tastnum .",
                            "",
                            "",
                            "{",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Tastnum =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            ":",
                            "_",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Tastnum Invio",
                            "Ctrl Des.",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Vol Gi\303\231",
                            "",
                            "Vol Su",
                            "",
                            "WEBHOME",
                            "Tastnum ,",
                            "",
                            "Tastnum /",
                            "",
                            "RSIST",
                            "Alt Des.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pausa",
                            "",
                            "Home",
                            "Freccia S\303\271",
                            "Pag. Su",
                            "",
                            "Freccia Sin.",
                            "",
                            "Freccia Des.",
                            "",
                            "Fine",
                            "Freccia Gi\303\231",
                            "Pag. Gi\303\231",
                            "Inserisci",
                            "Canc.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Win Sin.",
                            "Win Des.",
                            "APPS"};
// GLOBAL: LEGOBATMAN 0x00948270
char *g_unk00948270[222] = {"(LEER)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "\303\237",
                            "\302\264",
                            "R\303\274cktaste",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Z",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\234",
                            "+",
                            "Eingabe",
                            "Strg L.",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\226",
                            "\303\204",
                            "^",
                            "Umsch. L.",
                            "#",
                            "Y",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            ",",
                            ".",
                            "-",
                            "Umsch. R.",
                            "Num. *",
                            "Alt L.",
                            "Leertaste",
                            "Feststelltaste",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num-Taste",
                            "Rollen",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num .",
                            "",
                            "",
                            "{",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "\344",
                            "\366",
                            "?",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNBENANNT",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Eingabe",
                            "Strg R.",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. ,",
                            "",
                            "Num. /",
                            "",
                            "S-Abf",
                            "lt R.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Pos1",
                            "Pfeil Oben",
                            "Bild Auf",
                            "",
                            "Pfeil L.",
                            "",
                            "Pfeil R.",
                            "",
                            "Ende",
                            "Pfeil Unten",
                            "Bild Ab",
                            "Einfg",
                            "Entf",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Win-Taste L.",
                            "Win-Taste R.",
                            "APPS"};
// GLOBAL: LEGOBATMAN 0x009485e8
char *g_unk009485e8[222] = {"(VAC\303\215O)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "'",
                            "\302\241",
                            "Retroceso",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "`",
                            "+",
                            "Intro",
                            "Ctrl Izq.",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\221",
                            "\302\264",
                            "\302\272",
                            "May\303\272s Izq.",
                            "\303\207",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Coma",
                            "Punto",
                            "Menos",
                            "Mayus Der.",
                            "N\303\232M *",
                            "Alt Izq.",
                            "Espacio",
                            "Bloq May\303\272s",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Bloq N\303\232M",
                            "Bloq Despl",
                            "N\303\232M 7",
                            "N\303\232M 8",
                            "N\303\232M 9",
                            "N\303\232M -",
                            "N\303\232M 4",
                            "N\303\232M 5",
                            "N\303\232M 6",
                            "N\303\232M +",
                            "N\303\232M 1",
                            "N\303\232M 2",
                            "N\303\232M 3",
                            "N\303\232M 0",
                            "N\303\232M Punto",
                            "",
                            "",
                            "{",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "N\303\232M Igual",
                            "",
                            "",
                            "PISTA ANT",
                            "ARROBA",
                            "DOS PUNTOS",
                            "SUBRAYAR",
                            "KANJI",
                            "DETENER",
                            "AX",
                            "UNLABELED",
                            "",
                            "PISTA SIG",
                            "",
                            "",
                            "N\303\232M Intro",
                            "Ctrl Der.",
                            "",
                            "",
                            "SILENCIO",
                            "CALC",
                            "REPROD",
                            "",
                            "DETENER",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOL ABAJ",
                            "",
                            "VOL ARRI",
                            "",
                            "INICIOWEB",
                            "N\303\232M Coma",
                            "",
                            "N\303\232M /",
                            "",
                            "PETSIS",
                            "Alt Der.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pausa",
                            "",
                            "Inicio",
                            "Flecha Arr",
                            "Re P\303\241g",
                            "",
                            "Flecha Izq.",
                            "",
                            "Flecha Der.",
                            "",
                            "Fin",
                            "Flecha Abajo",
                            "Av P\303\241g",
                            "Insert",
                            "Supr",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Win Izq.",
                            "Win Der.",
                            "APPS"};
// GLOBAL: LEGOBATMAN 0x00948960
char *g_unk00948960[222] = {"(TOM)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "+",
                            "Accent",
                            "Tilbage",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\205",
                            "\302\250",
                            "Enter",
                            "V. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\206",
                            "\303\230",
                            "\302\275",
                            "V. Shift",
                            "Apostrof",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Komma",
                            "Punktum",
                            "Minus",
                            "H. Shift",
                            "Num. *",
                            "V. Alt",
                            "Mellemrumstast",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Punktum",
                            "",
                            "",
                            "{",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. Lig Med",
                            "",
                            "",
                            "PREVTRACK",
                            "ANF\303\230RSELSTEGN",
                            "STORT \303\206",
                            "SP\303\230RGSM\303\205LSTEGN",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UDEN ANGIVELSE",
                            "",
                            "N\303\206STESPOR",
                            "",
                            "",
                            "Num. Enter",
                            "H. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "REGN",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLNED",
                            "",
                            "VOLOP",
                            "",
                            "WEBHOME",
                            "Num. Komma",
                            "",
                            "Num. /",
                            "",
                            "Print Screen",
                            "H. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Pil Op",
                            "Page Up",
                            "",
                            "Pil Venstre",
                            "",
                            "Pil H\303\270jre",
                            "",
                            "End",
                            "Pil Ned",
                            "Page Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "V. Windowsknap",
                            "H. Windowsknap",
                            "APPS"};
// GLOBAL: LEGOBATMAN 0x00948cd8
char *g_unk00948cd8[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "/",
                            "\302\260",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\302\250",
                            "*",
                            "Enter",
                            "L. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "+",
                            "Apostrof",
                            "@",
                            "L. Shift",
                            "#",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Komma",
                            "Punt",
                            "Minus",
                            "R. Shift",
                            "Num. *",
                            "L. Alt",
                            "Spatie",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Punt",
                            "",
                            "",
                            "[",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "R. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Komma",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "R. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Omhoog",
                            "Pg Up",
                            "",
                            "Links",
                            "",
                            "Rechts",
                            "",
                            "End",
                            "Omlaag",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "L.Win",
                            "R.Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00949090
char *g_unk00949090[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "-",
                            "=",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "[",
                            "]",
                            "Enter",
                            "L. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            ";",
                            "'",
                            "GRAVE",
                            "L. Shift",
                            "#",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            ",",
                            ".",
                            "/",
                            "P. Shift",
                            "Num. *",
                            "L. Alt",
                            "Spacja",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. .",
                            "",
                            "",
                            "\\",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "P. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Comma",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "P. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "G\303\263ra",
                            "Page Up",
                            "",
                            "Lewo",
                            "",
                            "Prawo",
                            "",
                            "End",
                            "D\303\263\305\200",
                            "Page Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "L. Win",
                            "P. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00949448
char *g_unk00949448[238] = {
    "(empty)",
    "ESC",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "0",
    "-",
    "=",
    "Backspace",
    "Tab",
    "\320\231",
    "\320\246",
    "\320\243",
    "\320\232",
    "\320\225",
    "\320\235",
    "\320\223",
    "\320\250",
    "\320\251",
    "\320\227",
    "\320\245",
    "\320\252",
    "Enter",
    "\320\233\320\265\320\262.Ctrl",
    "\320\244",
    "\320\253",
    "\320\222",
    "\320\220",
    "\320\237",
    "\320\240",
    "\320\236",
    "\320\233",
    "\320\224",
    "\320\226",
    "\320\255",
    "`",
    "\320\233\320\265\320\262.Shift",
    "\\",
    "\320\257",
    "\320\247",
    "\320\241",
    "\320\234",
    "\320\230",
    "\320\242",
    "\320\254",
    "\320\221",
    "\320\256",
    ".",
    "\320\237\321\200\320\260\320\262.shift",
    "* (\321\206\320\270\321\204.\320\272\320\273.)",
    "\320\233\320\265\320\262.Alt",
    "\320\237\321\200\320\276\320\261\320\265\320\273",
    "Caps Lock",
    "F1",
    "F2",
    "F3",
    "F4",
    "F5",
    "F6",
    "F7",
    "F8",
    "F9",
    "F10",
    "Num Lock",
    "Scroll Lock",
    "7 (\321\206\320\270\321\204.\320\272\320\273.)",
    "8 (\321\206\320\270\321\204.\320\272\320\273.)",
    "9 (\321\206\320\270\321\204.\320\272\320\273.)",
    "- (\321\206\320\270\321\204.\320\272\320\273.)",
    "4 (\321\206\320\270\321\204.\320\272\320\273.)",
    "5 (\321\206\320\270\321\204.\320\272\320\273.)",
    "6 (\321\206\320\270\321\204.\320\272\320\273.)",
    "+ (\321\206\320\270\321\204.\320\272\320\273.)",
    "1 (\321\206\320\270\321\204.\320\272\320\273.)",
    "2 (\321\206\320\270\321\204.\320\272\320\273.)",
    "3 (\321\206\320\270\321\204.\320\272\320\273.)",
    "0 (\321\206\320\270\321\204.\320\272\320\273.)",
    ". (\321\206\320\270\321\204.\320\272\320\273.)",
    "",
    "",
    "|",
    "F11",
    "F12",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "F13",
    "F14",
    "F15",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "KANA",
    "",
    "",
    "ABNT_C1",
    "",
    "",
    "",
    "",
    "",
    "CONVERT",
    "",
    "NOCONVERT",
    "",
    "YEN",
    "ABNT_C2",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "= (\321\206\320\270\321\204.\320\272\320\273.)",
    "",
    "",
    "PREVTRACK",
    "AT",
    "COLON",
    "UNDERLINE",
    "KANJI",
    "STOP",
    "AX",
    "UNLABELED",
    "",
    "NEXTTRACK",
    "",
    "",
    "Enter (\321\206\320\270\321\204.\320\272\320\273.)",
    "\320\237\321\200\320\260\320\262.Ctrl",
    "",
    "",
    "MUTE",
    "CALC",
    "PLAY",
    "",
    "MEDIASTOP",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "VOLDOWN",
    "",
    "VOLUP",
    "",
    "WEBHOME",
    ", (\321\206\320\270\321\204.\320\272\320\273.)",
    "",
    "/ (\321\206\320\270\321\204.\320\272\320\273.)",
    "",
    "SysRq",
    "\320\237\321\200\320\260\320\262.Alt",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "Pause",
    "",
    "Home",
    "\320\222\320\262\320\265\321\200\321\205",
    "Page Up",
    "",
    "\320\222\320\273\320\265\320\262\320\276",
    "",
    "\320\222\320\277\321\200\320\260\320\262\320\276",
    "",
    "End",
    "\320\222\320\275\320\270\320\267",
    "Page Down",
    "Insert",
    "Delete",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "\320\233\320\265\320\262.Win",
    "\320\237\321\200\320\260\320\262.Win",
    "APPS",
    "POWER",
    "SLEEP",
    "",
    "",
    "",
    "WAKE",
    "",
    "WEBSEARCH",
    "WEBFAVORITES",
    "WEBREFRESH",
    "WEBSTOP",
    "WEBFORWARD",
    "WEBBACK",
    "MYCOMPUTER",
    "MAIL",
    "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00949800
char *g_unk00949800[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "Menos",
                            "Igual A",
                            "Retroceder",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "Ap\303\263strofo",
                            "Par\303\252nteses Esq.",
                            "Enter",
                            "Ctrl Esq.",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\207",
                            "~",
                            "Acento Grave",
                            "Shift Esq.",
                            "Par\303\252nteses Dto.",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "V\303\255rgula",
                            "Ponto",
                            "Barra Para A Direita",
                            "Shift Dto.",
                            "Num. *",
                            "Alt Esq.",
                            "Barra De Espa\303\247os",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Ponto",
                            "",
                            "",
                            "\\",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "Ctr Dto.",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Comma",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "Alt Dto.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pausa",
                            "",
                            "Home",
                            "Seta Para Cima",
                            "Pg Up",
                            "",
                            "Seta Para Esquerda",
                            "",
                            "Seta Para Direita",
                            "",
                            "End",
                            "Seta Para Baixo",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Win Esq.",
                            "Win Dto.",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00949bb8
char *g_unk00949bb8[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "Menos",
                            "Igual A",
                            "Retroceder",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "Ap\303\263strofo",
                            "Par\303\252nteses Esq.",
                            "Enter",
                            "Ctrl Esq.",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\207",
                            "~",
                            "Acento Grave",
                            "Shift Esq.",
                            "Par\303\252nteses Dto.",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "V\303\255rgula",
                            "Ponto",
                            "Barra Para A Direita",
                            "Shift Dto.",
                            "Num. *",
                            "Alt Esq.",
                            "Barra De Espa\303\247os",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Ponto",
                            "",
                            "",
                            "\\",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "Ctr Dto.",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "NUM COMMA",
                            "",
                            "NUM DIV",
                            "",
                            "SysRq",
                            "Alt Dto.",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pausa",
                            "",
                            "Home",
                            "Seta Para Cima",
                            "Pg Up",
                            "",
                            "Seta Para Esquerda",
                            "",
                            "Seta Para Direita",
                            "",
                            "End",
                            "Seta Para Baixo",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Win Esq.",
                            "Win Dto.",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x00949f70
char *g_unk00949f70[238] = {"(empty)",
                            "ESC",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "+",
                            "\\",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\205",
                            "\302\250",
                            "Enter",
                            "V. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\230",
                            "\303\206",
                            "|",
                            "V. Shift",
                            "'",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Komma",
                            "Punktum",
                            "-",
                            "H. Shift",
                            "Num. *",
                            "V. Alt",
                            "Space",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Punktum",
                            "",
                            "",
                            "<",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "H. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Comma",
                            "",
                            "Num. /",
                            "",
                            "SysRq",
                            "H. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "UP",
                            "Pg Up",
                            "",
                            "Venstre",
                            "",
                            "H\303\270yre",
                            "",
                            "End",
                            "Ned",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "V. Win",
                            "H. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x0094a328
char *g_unk0094a328[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "+",
                            "\302\264",
                            "Backspace",
                            "Tab",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\205",
                            "\302\250",
                            "Enter",
                            "V. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\226",
                            "\303\204",
                            "\302\247",
                            "V. Shift",
                            "'",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Kommatecken",
                            "Punkt",
                            "Minus",
                            "H. Shift",
                            "Num. *",
                            "V. Alt",
                            "Blanksteg",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Punkt",
                            "",
                            "",
                            "<",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "H. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Kommatecken",
                            "",
                            "Num. /",
                            "",
                            "Print Scrn",
                            "H. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Upp",
                            "Pg Up",
                            "",
                            "V\303\244nster",
                            "",
                            "H\303\266ger",
                            "",
                            "End",
                            "Ned",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "V. Win",
                            "H. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};
// GLOBAL: LEGOBATMAN 0x0094a6e0
char *g_unk0094a6e0[238] = {"(empty)",
                            "Esc",
                            "1",
                            "2",
                            "3",
                            "4",
                            "5",
                            "6",
                            "7",
                            "8",
                            "9",
                            "0",
                            "+",
                            "\302\264",
                            "Askelpalautin",
                            "Sarkain",
                            "Q",
                            "W",
                            "E",
                            "R",
                            "T",
                            "Y",
                            "U",
                            "I",
                            "O",
                            "P",
                            "\303\205",
                            "\302\250",
                            "Enter",
                            "V. Ctrl",
                            "A",
                            "S",
                            "D",
                            "F",
                            "G",
                            "H",
                            "J",
                            "K",
                            "L",
                            "\303\226",
                            "\303\204",
                            "\302\247",
                            "V. Shift",
                            "'",
                            "Z",
                            "X",
                            "C",
                            "V",
                            "B",
                            "N",
                            "M",
                            "Pilkku",
                            "Piste",
                            "Miinus",
                            "O.Vaihto",
                            "Num. *",
                            "V. Alt",
                            "V\303\244li",
                            "Caps Lock",
                            "F1",
                            "F2",
                            "F3",
                            "F4",
                            "F5",
                            "F6",
                            "F7",
                            "F8",
                            "F9",
                            "F10",
                            "Num Lock",
                            "Scroll Lock",
                            "Num. 7",
                            "Num. 8",
                            "Num. 9",
                            "Num. -",
                            "Num. 4",
                            "Num. 5",
                            "Num. 6",
                            "Num. +",
                            "Num. 1",
                            "Num. 2",
                            "Num. 3",
                            "Num. 0",
                            "Num. Piste",
                            "",
                            "",
                            "<",
                            "F11",
                            "F12",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "F13",
                            "F14",
                            "F15",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "KANA",
                            "",
                            "",
                            "ABNT_C1",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "CONVERT",
                            "",
                            "NOCONVERT",
                            "",
                            "YEN",
                            "ABNT_C2",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Num. =",
                            "",
                            "",
                            "PREVTRACK",
                            "AT",
                            "COLON",
                            "UNDERLINE",
                            "KANJI",
                            "STOP",
                            "AX",
                            "UNLABELED",
                            "",
                            "NEXTTRACK",
                            "",
                            "",
                            "Num. Enter",
                            "O. Ctrl",
                            "",
                            "",
                            "MUTE",
                            "CALC",
                            "PLAY",
                            "",
                            "MEDIASTOP",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "VOLDOWN",
                            "",
                            "VOLUP",
                            "",
                            "WEBHOME",
                            "Num. Kommatecken",
                            "",
                            "Num. /",
                            "",
                            "Print Scrn",
                            "O. Alt",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "Pause",
                            "",
                            "Home",
                            "Yl\303\266s",
                            "Pg Up",
                            "",
                            "Vasen",
                            "",
                            "Oikea",
                            "",
                            "End",
                            "Alas",
                            "Pg Down",
                            "Insert",
                            "Delete",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "",
                            "V. Win",
                            "O. Win",
                            "APPS",
                            "POWER",
                            "SLEEP",
                            "",
                            "",
                            "",
                            "WAKE",
                            "",
                            "WEBSEARCH",
                            "WEBFAVORITES",
                            "WEBREFRESH",
                            "WEBSTOP",
                            "WEBFORWARD",
                            "WEBBACK",
                            "MYCOMPUTER",
                            "MAIL",
                            "MEDIASELECT"};

// GLOBAL: LEGOBATMAN 0x009cff64
i32 (*PcInputCommandFilter)(i32, i32);

struct Unk_0051c7b0_s {
  u8 unk_00[0x408];
  u8 value; // 0x408
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0051c7b0
u8 Unk_0051c7b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0051c7c0
IDirectInput8A *CD3DInput::GetFactory() { return factory; }

// FUNCTION: LEGOBATMAN 0x0051c7d0
void InputRemapClass::FUN_0051c7d0(u8 v) { suppress_key_1 = v; }

// FUNCTION: LEGOBATMAN 0x0051c7e0
void InputRemapClass::SetActionKeysActive(i32 port, u8 active) {
  devices[port].action_keys_active = active;
}

// FUNCTION: LEGOBATMAN 0x0051c800
void InputRemapClass::FUN_0051c800(i32 v) { captured_port = v; }

// FUNCTION: LEGOBATMAN 0x0051c810
i32 InputRemapClass::FUN_0051c810() { return captured_port; }

// FUNCTION: LEGOBATMAN 0x0051c820
InputRemapClass::~InputRemapClass() { shutdown_state = 0; }

// FUNCTION: LEGOBATMAN 0x0051c830
void InputRemapClass::SetTolerences(f32 threshold, i32 motion, f32 ramp) {
  if (threshold >= 0.0f && threshold <= 1.0f) {
    axis_threshold = (i32)(threshold * 32767.0);
  }
  if (motion > 0) {
    motion_threshold = motion;
  }
  if (ramp >= 0.0f) {
    ramp_seconds = ramp;
  }
}

// GLOBAL: LEGOBATMAN 0x009cfaec
u8 PcMouseAxisModes[8];

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051c890
void InputRemapClass::SetMouseReadModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
  memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
  PcMouseAxisModes[0] = x_mode;
  PcMouseAxisModes[1] = y_mode;
  PcMouseAxisModes[2] = wheel_mode;
}

// static in saga-pc too; also used by the PCSettingsManager code further down
// GLOBAL: LEGOBATMAN 0x009cfaf4
static InputRemapClass *g_inputRemap = 0;

// FUNCTION: LEGOBATMAN 0x0051c8c0
InputRemapClass *PcInputGetRuntime(void) { return g_inputRemap; }

// FUNCTION: LEGOBATMAN 0x0051c8d0
void InputRemapClass::ClearOutAnalogueSystem() {
  for (i32 port = 0; port < 14; ++port) {
    for (i32 action = 0; action < 32; ++action) {
      devices[port].reset_pairs[action].first = 0;
      devices[port].reset_pairs[action].second = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051c910
void InputRemapClass::GetDeviceCaps(i32 port, i32 *buttons, i32 *axes,
                                    i32 *povs) {
  *buttons = devices[port].button_count;
  *axes = devices[port].axis_count;
  *povs = devices[port].pov_count;
}

// FUNCTION: LEGOBATMAN 0x0051c950
i32 InputRemapClass::FindMappingInList(KNOWNJOYPADMAPPINGS *records, i32 count,
                                       KNOWNJOYPADMAPPINGS *config) {
  for (i32 index = 0; index < count; ++index) {
    if (config->product_id == records[index].product_id &&
        config->key == records[index].key) {
      return index;
    }
  }
  return -1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051c9a0
i32 InputRemapClass::CRCThisVal(i32 previous, i32 value) {
  if (previous & 0x80000000) {
    return (previous * 2 + 1) ^ value ^ 0x12345678;
  }
  return (previous * 2) ^ value ^ 0x12345678;
}

// FUNCTION: LEGOBATMAN 0x0051c9d0
i32 InputRemapClass::CalcTempBufferCRC() {
  i32 hash = 0;
  for (i32 bank = 0; bank < 4; ++bank) {
    for (i32 action = 0; action < 32; ++action) {
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].value ^ 0x12345678;
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].kind ^ 0x12345678;
    }
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x0051cab0
i32 InputRemapClass::FindGlobalMapping(KNOWNJOYPADMAPPINGS *config) {
  for (i32 index = 0; index < 64; ++index) {
    if (config->product_id == primary[index].product_id &&
        config->key == primary[index].key) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051caf0
void InputRemapClass::UpdateMappingInList(KNOWNJOYPADMAPPINGS *arr, i32 count,
                                          KNOWNJOYPADMAPPINGS *entry) {
  i32 i = 0;
  for (; i < count; i++) {
    if (entry->product_id == arr[i].product_id && entry->key == arr[i].key) {
      break;
    }
  }
  if (i == count) {
    i = count - 1;
  }
  if (i > 0) {
    NuMemCpy(&arr[1], arr, i * 0x9c);
  }
  NuMemCpy(arr, entry, 0x9c);
}

// FUNCTION: LEGOBATMAN 0x0051cb70
void InputRemapClass::UpdateGlobalMapping(KNOWNJOYPADMAPPINGS *config) {
  UpdateMappingInList((KNOWNJOYPADMAPPINGS *)this, 64, config);
}

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_product);
#ifdef _MSC_VER
extern "C" int sprintf(char *buf, const char *fmt, ...);
#else
#include <stdio.h>
#endif
extern "C" void *memset(void *p, int v, size_t n);

extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix, int a,
                                    const char *mode);

// FUNCTION: LEGOBATMAN 0x0051cb80
void InputRemapClass::UpdateLocalMapping(KNOWNJOYPADMAPPINGS *) {}

// FUNCTION: LEGOBATMAN 0x0051cb90
void InputRemapClass::LoadKnownMappings(void *dest, const char *path) {
  char name[0x400];
  int magic;
  int version = 0;
  if (g_PCSettings.f408 == 0) {
    NuStrCpy(name, path);
    NuStrCat(name, "Mappings.dat");
    memset(dest, 0, 0x2700);
    FILE *f = (FILE *)PcOpenPlatformFile(name, "", 0, "rb");
    if (f != NULL) {
      int size;
      fseek(f, 0, 2);
      size = ftell(f);
      fseek(f, 0, 0);
      fread(&magic, 4, 1, f);
      if (magic == 0x4d415056) {
        fread(&version, 4, 1, f);
        size -= 8;
      } else {
        fseek(f, 0, 0);
      }
      if (version == 0x13) {
        fread(dest, size, 1, f);
      }
      fclose(f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051ccb0
void InputRemapClass::LoadGlobalKnownMappings() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  memset(this, 0, 0x2700);
  LoadKnownMappings(this, buf);
}

// FUNCTION: LEGOBATMAN 0x0051cd20
void InputRemapClass::LoadLocalKnownMappings(i32) {}

// FUNCTION: LEGOBATMAN 0x0051cd30
void InputRemapClass::SaveLocalKnownMappings() {}

// FUNCTION: LEGOBATMAN 0x0051cd40
void InputRemapClass::MakeControllerName(const char *src, char *dst) {
  char *out;
  char *in;
  NuMemCpy(dst, src, 0x3f);
  dst[0x3f] = 0;
  out = dst;
  for (in = dst; *in != 0; in++) {
    char c = *in;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_') {
      *out++ = c;
    }
  }
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x0051d7f0
void InputRemapClass::SetEnumeratorVariation(i32 v) { preferred_key = v; }

// FUNCTION: LEGOBATMAN 0x0051d9a0
i32 InputRemapClass::GametoKnownMapping(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051d9b0
void InputRemapClass::GetUCComponentCounts(XINPUT_CAPABILITIES *caps,
                                           DEVICEPORT *record) {
  record->pov_count = 0;
  record->button_count = 0;
  record->axis_count = 5;
  if (record->product.Data1 == 0x028e045e ||
      record->product.Data1 == 0x0719045e) {
    record->button_count = 10;
    record->pov_count = 1;
    record->left_trigger = 0xffff;
    record->right_trigger = 0xffff;
  } else {
    record->left_trigger = caps->Vibration.wLeftMotorSpeed;
    record->right_trigger = caps->Vibration.wRightMotorSpeed;
    for (i32 bit = 0; bit < 32; ++bit) {
      if (caps->Gamepad.wButtons & (1 << bit)) {
        ++record->button_count;
      }
    }
    if ((caps->Gamepad.wButtons & 15) == 15) {
      record->button_count -= 4;
      record->pov_count = 1;
    }
  }
}

i32 FUN_0073c990(f32 v);

static inline void PadAbs2(f32 a, f32 b, f32 &abs_a, f32 &abs_b) {
  abs_b = NuFabs(b);
  abs_a = NuFabs(a);
}

// FUNCTION: LEGOBATMAN 0x0051da90
void InputRemapClass::UCStretchToCorners(i16 *x, i16 *y) {
  f32 vx = (f32)*x;
  f32 vy = (f32)*y;
  f32 ay;
  f32 ax;
  PadAbs2(vy, vx, ay, ax);
  f32 square = ay * ay + ax * ax;
  f32 magnitude = NuFsqrt(square);
  f32 ratio;
  if (ay > ax) {
    ratio = (f32)(32767.0 / ay);
  } else if (ax != 0.0f) {
    ratio = (f32)(32767.0 / ax);
  } else {
    ratio = 1.0f;
  }
  f32 scale = ratio * magnitude;
  ratio = (f32)(scale * 0.000030517578125);
  vx = ratio * vx;
  vy = ratio * vy;
  if (vx < -32767.0) {
    vx = -32767.0f;
  }
  if (vx > 32767.0) {
    vx = 32767.0f;
  }
  if (vy < -32767.0) {
    vy = -32767.0f;
  }
  if (vy > 32767.0) {
    vy = 32767.0f;
  }
  *x = (i16)(i32)vx;
  *y = (i16)(i32)vy;
}

struct Unk0051dc90Device {
  PC_INPUT_BINDING bindings[4];
  char pad10[0x17c - 0x10];
};

// FUNCTION: LEGOBATMAN 0x0051dc00
i32 InputRemapClass::ButtonConfigured(i32 button) {
  for (i32 index = 0; index < shutdown_state; ++index) {
    if (commands[index].active == 3 && commands[index].button == button) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051dc40
i32 InputRemapClass::AnalogueConfigured(i32 axis, i32 active) {
  for (i32 index = 0; index < shutdown_state; ++index) {
    if (commands[index].active == active && commands[index].axis == axis) {
      return index;
    }
  }
  return -1;
}

// Clears the pad direction bits that the first four bindings map to joystick
// buttons 0x80-0x83.
// FUNCTION: LEGOBATMAN 0x0051dc90
u32 InputRemapClass::ClearPovifRemapedToAnalogue(i32 port, u32 buttons) {
  PC_INPUT_BINDING *binding = devices[port].bindings;
  for (i32 i = 0; i < 4; ++i) {
    i32 value = binding[i].value;
    if (binding[i].kind == 1) {
      if (value == 0x80) {
        buttons &= ~0x1000;
      }
      if (value == 0x82) {
        buttons &= ~0x4000;
      }
      if (value == 0x83) {
        buttons &= ~0x8000;
      }
      if (value == 0x81) {
        buttons &= ~0x2000;
      }
    }
  }
  return buttons;
}

// FUNCTION: LEGOBATMAN 0x0051ddb0
void InputRemapClass::CopyCTRLMap(i32 idx, i32 flag, i32 slot) {
  if (idx >= 0) {
    if (flag != 0) {
      auxiliary_ports[slot] = idx;
      NuMemCpy(auxiliary_bindings[slot], devices[idx].bindings,
               sizeof(auxiliary_bindings[slot]));
    } else {
      NuMemCpy(devices[idx].bindings, auxiliary_bindings[slot],
               sizeof(auxiliary_bindings[slot]));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051de20
void InputRemapClass::CopyResetScannedPorts() {
  for (i32 port = 0; port < 14; ++port) {
    staged_capture[port] = captures[port];
    captures[port].kind[2] = 0;
    captures[port].kind[0] = 0;
    captures[port].kind[1] = 0;
    if (mouse.port_activity[port]) {
      --mouse.port_activity[port];
      if (staged_capture[port].kind[2] || staged_capture[port].kind[0] ||
          staged_capture[port].kind[1]) {
        mouse.port_activity[port] = 5;
      }
    }
  }
  completed_mask = 0;
}

// GLOBAL: LEGOBATMAN 0x009cf6e8
static const char *PcKeyboardLayoutNames[256] = {0};
// GLOBAL: LEGOBATMAN 0x009cfd50
static char PcKeyboardLayoutText[512] = {0};

// FUNCTION: LEGOBATMAN 0x0051dea0
void InputRemapClass::GenerateAsciiKeyTable(i32 layout_id) {
  char *text = PcKeyboardLayoutText;
  char name[16];
  sprintf(name, "%08.8i32x", layout_id);
  HKL layout = LoadKeyboardLayoutA(name, 1);
  for (i32 key = 0; key < 255; ++key) {
    PcKeyboardLayoutNames[key] = "?";
    u32 character = MapVirtualKeyExA(key, 3, layout);
    if (character >= 0x20 && character <= 0x5a) {
      PcKeyboardLayoutNames[key] = text;
      text[0] = character;
      text[1] = 0;
      text += 2;
    }
  }
}

i32 g_unk009cff60;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051df30
void InputRemapClass::SetMenuMapping(i32 value) {
  if (value != keyboard_ui_override) {
    keyboard_ui_override = value;
    g_unk009cff60 = 6;
  } else {
    keyboard_ui_override = value;
  }
}

void (*g_unk009cff88)(i32 code, char *text);

// FUNCTION: LEGOBATMAN 0x0051df60
void InputRemapClass::ReadPlayerInput() {}

// FUNCTION: LEGOBATMAN 0x0051df70
void InputRemapClass::ResetMousePos() {
  mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0051dfd0
extern "C" iptr PcInput_SetValue_0051dfd0(iptr value) {
  (*(iptr *)&g_unk009cff88) = value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x0051dfe0
i32 InputRemapClass::InputIsSet(i32 port, i32 action, i32 auxiliary, i32 bank) {
  if (auxiliary) {
    return auxiliary_bindings[bank][action].kind != 0;
  }
  return devices[port].bindings[action].kind != 0;
}

// FUNCTION: LEGOBATMAN 0x0051e020
void InputRemapClass::SetDontForceKeyStrings(i32 v) {
  mouse.custom_bindings_active = v;
}

// FUNCTION: LEGOBATMAN 0x0051e030
i32 InputRemapClass::GetNumGameOutputs() { return shutdown_state; }

// FUNCTION: LEGOBATMAN 0x0051e040
i32 InputRemapClass::GetGameStringTable() { return replay_frame; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e050
i32 InputRemapClass::GetAPIStringTable() { return replay_length; }

// FUNCTION: LEGOBATMAN 0x0051e060
// from saga-pc nu2api/PCInput.cpp
void InputRemapClass::SetGameInput(i32 index, i32 unknown_00, i32 field_01,
                                   i32 unknown_02, u16 unknown_04) {
  if ((u32)index > 31) {
    return;
  }
  for (i32 i = 0; i < 32; ++i) {
    if (unknown_00 == commands[i].active) {
      if (field_01 >= 0 && field_01 == commands[i].axis) {
        return;
      }
      if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
        return;
      }
    }
  }
  commands[index].active = (i8)unknown_00;
  commands[index].axis = (i8)field_01;
  commands[index].button = (i8)unknown_02;
  commands[index].value = unknown_04;
}

// FUNCTION: LEGOBATMAN 0x0051e0f0
// from saga-pc nu2api/PCInput.cpp
i32 InputRemapClass::GetGameInputInfo(i32 action, i32 *active, i32 *axis,
                                      i32 *button, i32 *value) {
  if (action < 0 || action >= 32) {
    return 0;
  }
  if (active != NULL) {
    *active = commands[action].active;
  }
  if (axis != NULL) {
    *axis = commands[action].axis;
  }
  if (button != NULL) {
    *button = commands[action].button;
  }
  if (value != NULL) {
    *value = commands[action].value;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0051e160
// from saga-pc nu2api/PCInput.cpp
i32 InputRemapClass::FindGameInputIndex(i32 active, i32 code) {
  i32 button;
  i32 axis;
  i32 mode;
  for (i32 action = 0; action < 32; ++action) {
    GetGameInputInfo(action, &mode, &axis, &button, NULL);
    if (active == mode) {
      if (active == 3) {
        if (button == code) {
          return action;
        }
      } else if (active == 1) {
        if (axis == code) {
          return action;
        }
      } else if (active == 2) {
        if (axis == code) {
          return action;
        }
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051e240
extern "C" i32 PcInput_GetFirstKeyboardPort(void) { return 10; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e250
extern "C" void PcInputSetActionOrder(const i8 *order) {
  i8 *destination;
  i32 value;
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    destination = PcInputActionOrder;
    do {
      value = *order++;
      *destination++ = value;
    } while (value >= 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051e280
// from saga-pc nu2api/PCInput.cpp
extern "C" BOOL IsXInputProduct(const GUID *product) {
  IWbemLocator *locator = NULL;
  IEnumWbemClassObject *enumerator = NULL;
  IWbemClassObject *devices[20] = {NULL};
  IWbemServices *services = NULL;
  BSTR namespace_name = NULL;
  BSTR device_id = NULL;
  BSTR class_name = NULL;
  DWORD returned = 0;
  bool is_xinput = false;
  UINT index = 0;
  VARIANT value;
  HRESULT hr;

  hr = CoInitialize(NULL);
  bool cleanup_com = SUCCEEDED(hr);

  hr = CoCreateInstance(__uuidof(WbemLocator), NULL, CLSCTX_INPROC_SERVER,
                        __uuidof(IWbemLocator), (LPVOID *)&locator);
  if (FAILED(hr) || locator == NULL) {
    goto cleanup;
  }

  namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
  if (namespace_name == NULL) {
    goto cleanup;
  }
  class_name = SysAllocString(L"Win32_PNPEntity");
  if (class_name == NULL) {
    goto cleanup;
  }
  device_id = SysAllocString(L"DeviceID");
  if (device_id == NULL) {
    goto cleanup;
  }

  hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL,
                              &services);
  if (FAILED(hr) || services == NULL) {
    goto cleanup;
  }

  CoSetProxyBlanket((IUnknown *)services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                    NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                    NULL, EOAC_NONE);

  hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
  if (FAILED(hr) || enumerator == NULL) {
    goto cleanup;
  }

  for (;;) {
    hr = enumerator->Next(10000, 20, devices, &returned);
    if (FAILED(hr)) {
      goto cleanup;
    }
    if (returned == 0) {
      break;
    }

    for (index = 0; index < returned; index++) {
      hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
      if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
        if (wcsstr(value.bstrVal, L"IG_")) {
          DWORD pid = 0;
          DWORD vid = 0;
          WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
          if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
            vid = 0;
          }
          WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
          if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
            pid = 0;
          }

          DWORD vid_pid = MAKELONG(vid, pid);
          if (vid_pid == product->Data1) {
            is_xinput = true;
            goto cleanup;
          }
        }
      }
      if (devices[index]) {
        devices[index]->Release();
        devices[index] = NULL;
      }
    }
  }

cleanup:
  if (namespace_name) {
    SysFreeString(namespace_name);
  }
  if (device_id) {
    SysFreeString(device_id);
  }
  if (class_name) {
    SysFreeString(class_name);
  }
  for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
    if (devices[index]) {
      devices[index]->Release();
      devices[index] = NULL;
    }
  }
  if (enumerator) {
    enumerator->Release();
    enumerator = NULL;
  }
  if (locator) {
    locator->Release();
    locator = NULL;
  }
  if (services) {
    services->Release();
    services = NULL;
  }

  if (cleanup_com) {
    CoUninitialize();
  }

  return is_xinput;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e590
extern "C" void ConfigureJoystickRanges(IDirectInputDevice8A *device) {
  if (device == NULL) {
    return;
  }
  DIPROPRANGE range;
  range.diph.dwSize = sizeof(range);
  range.diph.dwHeaderSize = sizeof(range.diph);
  range.diph.dwHow = DIPH_BYOFFSET;
  range.lMin = -32768;
  range.lMax = 32767;
  range.diph.dwObj = DIJOFS_X;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = DIJOFS_Y;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = DIJOFS_Z;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 12;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 16;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 20;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 24;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 28;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 176;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 180;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 184;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 188;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 192;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 196;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 200;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 204;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 208;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 212;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 216;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 220;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 224;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 228;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 232;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 236;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 240;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 244;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 248;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 252;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, lFRy);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, lFRz);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, rglFSlider[0]);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, rglFSlider[1]);
  device->SetProperty(DIPROP_RANGE, &range.diph);
}

// GLOBAL: LEGOBATMAN 0x009cfb50
static u8 g_nuKeyboardPages[0x200] = {0};
// GLOBAL: LEGOBATMAN 0x009cff51
static i8 g_nuKeyboardPageIndex = 0;

// FUNCTION: LEGOBATMAN 0x0051e8b0
CD3DInput::CD3DInput() {
  rescan_interval = 0.0f;
  rescan_timer = 0.0f;
  mouse_enabled = true;
  rescan_count = 0;
  device_count = 0;
  mouse_cooperative = 1;
  poll_status = 0;
  keyboard = NULL;
  g_nuKeyboardPageIndex = 0;
  memset(g_nuKeyboardPages, 0, 0x100);
  memset(g_nuKeyboardPages + 0x100, 0, 0x100);
}

// FUNCTION: LEGOBATMAN 0x0051e910
CD3DInput::~CD3DInput() {
  rescan_interval = 0.0f;
  rescan_count = 0;
  rescan_timer = 0.0f;
  device_count = 0;
}

// GLOBAL: LEGOBATMAN 0x009d02a9
signed char g_pcInputUnk009d02a9;

// from saga-pc nu2api/PCInput.cpp; mouse.position[0] at 0x62fc+0x30 (PCInput.h)

extern HWND g_hwnd_0ad31c4;

// FUNCTION: LEGOBATMAN 0x0051e920
i32 CD3DInput::GetMouseCaps(i32 *axes, i32 *buttons) {
  if (mouse_axes != 0 && mouse_buttons != 0) {
    *axes = mouse_axes;
    *buttons = mouse_buttons;
    return 1;
  }
  *axes = 0;
  *buttons = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051e960
i32 CD3DInput::SetMouseExclusive(i32 value) {
  i32 previous = mouse_cooperative;
  if (previous == value) {
    return value;
  }
  mouse_cooperative = value;
  if (mouse != 0) {
    mouse->Unacquire();
    if (value) {
      mouse->SetCooperativeLevel(g_hwnd_0ad31c4,
                                 DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    } else {
      mouse->SetCooperativeLevel(g_hwnd_0ad31c4,
                                 DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    }
    mouse->Acquire();
  }
  return previous;
}

i8 PcMouseSampleIndex;
// GLOBAL: LEGOBATMAN 0x009cfb24
Unk_009cfb24_s g_unk009cfb24;

// GLOBAL: LEGOBATMAN 0x009cff58
static i32 nu_keyboard_device_flags;

// FUNCTION: LEGOBATMAN 0x0051e9c0
void CD3DInput::SetMouseEnabled(bool enabled) { mouse_enabled = enabled; }

// FUNCTION: LEGOBATMAN 0x0051e9d0
DIMOUSESTATE2 *CD3DInput::ReadMouse() {
  if ((nu_keyboard_device_flags & 1) || mouse == 0 || !mouse_enabled) {
    return 0;
  }
  if (mouse->Poll() < 0) {
    mouse->Acquire();
    i32 old = mouse_cooperative;
    mouse_cooperative = old == 0;
    SetMouseExclusive(old);
    return 0;
  }
  PcMouseSampleIndex ^= 1;
  mouse->GetDeviceState(20,
                        &((DIMOUSESTATE2 *)&g_unk009cfb24)[PcMouseSampleIndex]);
  return &((DIMOUSESTATE2 *)&g_unk009cfb24)[PcMouseSampleIndex];
}

// FUNCTION: LEGOBATMAN 0x0051ea60
void Unk_0051ea60(void) {}

// GLOBAL: LEGOBATMAN 0x0094aab8
i32 g_unk0094aab8 = 20;

// FUNCTION: LEGOBATMAN 0x0051ea70
i32 Unk_0051ea70(void) { return g_unk0094aab8; }

// FUNCTION: LEGOBATMAN 0x0051ea80
i32 Unk_0051ea80(void) { return g_unk0094aab8; }

// FUNCTION: LEGOBATMAN 0x0051ea90
void Unk_0051ea90(void) {}

// FUNCTION: LEGOBATMAN 0x0051eaa0
extern "C" void NuMouseRead(void) {}

// GLOBAL: LEGOBATMAN 0x009cfb20
static u32 mbuttons = 0;
// GLOBAL: LEGOBATMAN 0x009cfb4c
static u32 PcMousePressedMask = 0;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eab0
u32 NuMouseReadButtons(void) { return mbuttons; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eac0
extern "C" u32 PcMouseGetPressedMask(void) { return PcMousePressedMask; }

// FUNCTION: LEGOBATMAN 0x0051ead0
u32 FUN_0051ead0(i32 button) {
  if (button >= 0 && button < 4u) {
    return mbuttons & (1 << button);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051eaf0
u32 FUN_0051eaf0(i32 button) {
  if (button >= 0 && button < 4u) {
    return PcMousePressedMask & (1 << button);
  }
  return 0;
}

// SYNTHETIC: LEGOBATMAN 0x0051eb10 InputRemapClass::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0051eb40
void CD3DInput::ReInitialize() {}

// FUNCTION: LEGOBATMAN 0x0051eb50
void CD3DInput::ResetDetectionTimer(f32 interval, i32 count) {
  rescan_interval = interval;
  rescan_count = count;
  rescan_timer = interval;
}

// GLOBAL: LEGOBATMAN 0x009cff5c
i32 nu_keyboard_key_index;
extern i32 g_unk009cff60;
// GLOBAL: LEGOBATMAN 0x009cff90
i32 g_unk009cff90;
i32 nu_keyboard_no_key_state;

// FUNCTION: LEGOBATMAN 0x0051eb70
i32 CD3DInput::MouseExist() { return mouse != NULL; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eb80
i32 CD3DInput::KeyboardExist() { return keyboard != NULL; }

// FUNCTION: LEGOBATMAN 0x0051eb90
u8 *CD3DInput::ReadKey() {
  i8 page_index;
  i32 i;
  i32 next_key_index;
  i32 pressed;

  poll_status = 0;
  if ((nu_keyboard_device_flags & 2) == 0 && keyboard != 0) {
    poll_status = 1;
    if (keyboard->Poll() < 0) {
      if (keyboard->Acquire() < 0) {
        memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
               nu_keyboard_owner.key_count);
        return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
      }
      keyboard->Poll();
    }

    g_nuKeyboardPageIndex ^= 1;
    if (keyboard->GetDeviceState(
            0x100, g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100) != 0) {
      memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
             nu_keyboard_owner.key_count);
      return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
    }
    page_index = g_nuKeyboardPageIndex;
    g_unk009cff90 = nu_keyboard_key_index;
    next_key_index = 0;
    pressed = 0;
    for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
      if (g_nuKeyboardPages[page_index * 0x100 + i] != 0 &&
          nu_keyboard_key_index != i) {
        next_key_index = i;
        break;
      }
    }

    if (g_unk009cff60 != 0) {
      --g_unk009cff60;
      if (next_key_index != 0) {
        g_unk009cff60 = 6;
      }
      memset(g_nuKeyboardPages + page_index * 0x100, 0,
             nu_keyboard_owner.key_count);
    } else if (next_key_index != 0) {
      nu_keyboard_key_index = next_key_index;
      pressed = 1;
    }
    if (!pressed && nu_keyboard_key_index != 0 &&
        g_nuKeyboardPages[page_index * 0x100 + nu_keyboard_key_index] == 0) {
      nu_keyboard_key_index = 0;
    }
    if (nu_keyboard_key_index == 0) {
      nu_keyboard_no_key_state = 0;
    }
    return g_nuKeyboardPages + page_index * 0x100;
  }

  memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
         nu_keyboard_owner.key_count);
  return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
}

// FUNCTION: LEGOBATMAN 0x0051ed00
extern "C" f32 PcMouseGetAccumulatedX(void) {
  return g_inputRemap->mouse.accumulated[0];
}

// FUNCTION: LEGOBATMAN 0x0051ed10
extern "C" f32 PcMouseGetAccumulatedY(void) {
  return g_inputRemap->mouse.accumulated[1];
}

// FUNCTION: LEGOBATMAN 0x0051ed20
extern "C" f32 PcMouseGetAccumulatedZ(void) {
  return g_inputRemap->mouse.accumulated[2];
}

// FUNCTION: LEGOBATMAN 0x0051ed30
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
  InputRemapClass *m = g_inputRemap;
  f32 value = m->mouse.delta[axis] - m->mouse.smoothed[axis];
  value = value * 0.125 + m->mouse.smoothed[axis];
  m->mouse.smoothed[axis] = value;
  value = value * 4.0;
  if (NuFabs(value) < 0.01f) {
    value = 0.0f;
  }
  return value;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edb0
extern "C" f32 NuMouseReadXRel(void) { return NuMouseSmoothAxis(0); }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edc0
extern "C" f32 NuMouseReadYRel(void) { return NuMouseSmoothAxis(1); }

// FUNCTION: LEGOBATMAN 0x0051edd0
extern "C" f32 NuMouseReadZRel(void) {
  return (f32)(g_inputRemap->mouse.delta[2] * -4.0);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edf0
extern "C" f32 NuMouseReadXVel(void) {
  return (f32)(g_inputRemap->mouse.delta[0] * -4.0);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ee10
extern "C" f32 NuMouseReadYVel(void) {
  return (f32)(g_inputRemap->mouse.delta[1] * -4.0);
}

// FUNCTION: LEGOBATMAN 0x0051ee30
extern "C" f32 NuMouseReadZVel(void) {
  return (f32)(g_inputRemap->mouse.delta[2] * -4.0);
}

// FUNCTION: LEGOBATMAN 0x0051ee50
extern "C" f32 PcInputMouseX(void) { return g_inputRemap->mouse.position[0]; }

// FUNCTION: LEGOBATMAN 0x0051ee60
extern "C" f32 PcInputMouseY(void) { return g_inputRemap->mouse.position[1]; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ee70
extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
  g_inputRemap->SetTolerences(threshold, motion, ramp);
}

// FUNCTION: LEGOBATMAN 0x0051eea0
extern "C" i32 PcInputBindingKind(i32 device, i32 binding, i32 auxiliary,
                                  i32 auxiliary_port) {
  if (auxiliary != 0) {
    return g_inputRemap->auxiliary_bindings[auxiliary_port][binding].kind;
  }
  return g_inputRemap->devices[device].bindings[binding].kind;
}

// FUNCTION: LEGOBATMAN 0x0051eee0
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputClearBindings(i32 device, i32 auxiliary,
                                     i32 auxiliary_port) {
  PC_INPUT_BINDING *bindings;
  if (auxiliary != 0) {
    bindings = g_inputRemap->auxiliary_bindings[auxiliary_port];
  } else {
    if (device < 0) {
      return;
    }
    bindings = g_inputRemap->devices[device].bindings;
  }
  for (i32 i = 0; i < 32; ++i) {
    bindings[i].kind = 0;
    bindings[i].value = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0051ef40
i32 Unk_0051ef40(i32 port, i32 kind, i32 value) {
  return g_inputRemap->PadInputUsed(port, kind, value);
}

// FUNCTION: LEGOBATMAN 0x0051ef60
extern "C" i32 PcInputDevicePresent(i32 device) {
  if (device >= 0) {
    return g_inputRemap->devices[device].kind != 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051ef90
void PcInputCopyCapture(i32 idx, i32 flag, i32 slot) {
  g_inputRemap->CopyCTRLMap(idx, flag, slot);
}

// FUNCTION: LEGOBATMAN 0x0051efb0
extern "C" void PcInputResetMouseMotion(void) {
  InputRemapClass *runtime = g_inputRemap;
  runtime->mouse.accumulated[2] = 0.0f;
  runtime->mouse.accumulated[1] = 0.0f;
  runtime->mouse.accumulated[0] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0051efd0
extern "C" i32 FUN_0051efd0(i32 player) {
  i32 port = NuPadGetPort(player);
  if (port == 10 || port == 12) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051eff0
extern "C" i32 FUN_0051eff0(i32 player) {
  i32 port = NuPadGetPort(player);
  if (port == 10 || port == 12) {
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f010
extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 10 && port <= 13;
}

// GLOBAL: LEGOBATMAN 0x0094aac0
KNOWNJOYPADMAPPINGS PcStaticInputConfigs[24] = {
    {"USB Joystick     ",
     0x30e8f,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"XBOX 360 For Windows (Controller)",
     0x28e045e,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 10, 1, 5}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 3, 3}, {2, 4, 4}},
       {{0}, {2, 6, 6}, {0}, {2, 7, 7}}}},
     {{0},
      {0},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 1},
      {1},
      {1, 2},
      {1, 6},
      {1, 8},
      {1, 9},
      {1, 7},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Controller (Xbox 360 Wireless Receiver for Windows)",
     0x719045e,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 10, 1, 5}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 3, 3}, {2, 4, 4}},
       {{0}, {2, 6, 6}, {0}, {2, 7, 7}}}},
     {{0},
      {0},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 1},
      {1},
      {1, 2},
      {1, 6},
      {1, 8},
      {1, 9},
      {1, 7},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"PS Vibration Feedback Converter ",
     0x50c12,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 11},
      {1, 9},
      {1, 10},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Rockfire PSX\\USB Bridge",
     0x20500583,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}, {{0}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 1},
      {1},
      {1, 2},
      {1, 10},
      {1, 8},
      {1, 9},
      {1, 11},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logic3 12 button vibration",
     0x31207b5,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 1},
      {1, 3},
      {1, 2},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Interact Gaming Device",
     0x262a05fd,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 10, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}, {{0}}}},
     {{1, 8},
      {1, 9},
      {1, 6},
      {1, 7},
      {1, 1},
      {1, 4},
      {1, 3},
      {1},
      {1, 10},
      {1, 2},
      {1, 5},
      {1, 11},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Keyboard",
     1,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 255}},
     0,
     5,
     0,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}, {{0}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"Keyboard",
     2,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 255}},
     0,
     5,
     1,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}, {{0}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"Keyboard",
     3,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 255}},
     0,
     5,
     0,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}, {{0}}}},
     {{7, 16},
      {7, 18},
      {7, 2},
      {7, 4},
      {7, 72},
      {7, 77},
      {7, 80},
      {7, 75},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 20},
      {7, 35},
      {7, 34},
      {7, 33}}},
    {"Keyboard",
     4,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 255}},
     0,
     5,
     1,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}, {{0}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"PLAYSTATION(R)3 Controller",
     0x268054c,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 2}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {0, 5, 5}, {0, 2, 2}}, {{0}}}},
     {{1, 8},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 12},
      {1, 13},
      {1, 14},
      {1, 15},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 4},
      {1, 5},
      {1, 6},
      {1, 7}}},
    {"Saitek P2900 Wireless Pad",
     0x40c06a3,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 14, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"4 axis 16 button joystick",
     0x6676666,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 16, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}, {{0}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 8},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 12},
      {1, 13},
      {1, 14},
      {1, 15}}},
    {"MP-8888 USB Joypad",
     0x88880925,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}, {{0}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"2 in 1 DT",
     0xb320044f,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logitech RumblePad 2 USB",
     0xc218046d,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     10,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}, {{0}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logitech Dual Action",
     0xc216046d,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     8,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}, {{0}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Dual Analog Rumble Pad",
     0x1100f30,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 1},
      {1, 3},
      {1, 2},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Thrustmaster vibrating gamepad",
     0xb312044f,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"4-Axis,12-Button with POV",
     0xa0090583,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Saitek P2600 Rumble Force Pad",
     0x5f0d06a3,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"T Mini",
     0xd001044f,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Dual Analog Pad",
     0x1120f30,
     {{0, 0, {0, 0, 80, 73, 68, 86, 73, 68}, 12, 1, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}, {{0}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 1},
      {1, 3},
      {1, 2},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}}};

// FUNCTION: LEGOBATMAN 0x0051d5f0
KNOWNJOYPADMAPPINGS *
InputRemapClass::FindKnownCTRLMappingsVariation(u8 mask, i32 port, i32 key) {
  if (port < 0) {
    return NULL;
  }
  if (mask & 4) {
    for (i32 i = 0; i < 64; ++i) {
      if (secondary[i].product_id == devices[port].product.Data1 &&
          (key < 0 || secondary[i].key == key)) {
        return &secondary[i];
      }
    }
  }
  if (mask & 2) {
    for (i32 i = 0; i < 64; ++i) {
      if (primary[i].product_id == devices[port].product.Data1 &&
          (key < 0 || primary[i].key == key)) {
        return &primary[i];
      }
    }
  }
  if (mask & 1) {
    for (u32 i = 0;
         i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
         ++i) {
      if (PcStaticInputConfigs[i].product_id == devices[port].product.Data1 &&
          (key < 0 || PcStaticInputConfigs[i].key == key)) {
        return &PcStaticInputConfigs[i];
      }
    }
  }
  return NULL;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051d710
KNOWNJOYPADMAPPINGS *InputRemapClass::FindNamedCTRLMappings(u8 mask,
                                                            const char *name) {
  if (mask & 4) {
    for (i32 i = 0; i < 64; ++i) {
      if (NuStrICmp(secondary[i].name, name) == 0) {
        return &secondary[i];
      }
    }
  }
  if (mask & 2) {
    for (i32 i = 0; i < 64; ++i) {
      if (NuStrICmp(primary[i].name, name) == 0) {
        return &primary[i];
      }
    }
  }
  if (mask & 1) {
    for (u32 i = 0;
         i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
         ++i) {
      if (NuStrICmp(PcStaticInputConfigs[i].name, name) == 0) {
        return &PcStaticInputConfigs[i];
      }
    }
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009cff54
void (*g_unk009cff54)(void *);

// FUNCTION: LEGOBATMAN 0x0051f030
void PcInputSetRuntimeCallback(void (*callback)(void *)) {
  g_unk009cff54 = callback;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f040
extern "C" void PcInputAuxiliaryMasks(u32 *buttons, u32 *axes, i32 bank) {
  InputRemapClass *runtime = g_inputRemap;
  u32 button_mask = 0;
  u32 axis_mask = 0;
  for (i32 action = 0; action < 32; ++action) {
    i32 active;
    i32 axis;
    i32 button;
    if (((InputRemapClass *)runtime)
            ->GetGameInputInfo(action, &active, &axis, &button, NULL) &&
        active != 0 && runtime->auxiliary_bindings[bank][action].kind != 0) {
      if (button >= 0) {
        button_mask |= 1 << button;
      }
      if (axis >= 0) {
        axis_mask |= 1 << axis;
      }
    }
  }
  *buttons = button_mask;
  *axes = axis_mask;
}

// FUNCTION: LEGOBATMAN 0x0051f0d0
extern "C" u32 PcInputAuxiliaryActionMask(i32 bank) {
  InputRemapClass *runtime = g_inputRemap;
  u32 mask = 0;
  for (i32 action = 0; action < 32; ++action) {
    i32 active;
    if (((InputRemapClass *)runtime)
            ->GetGameInputInfo(action, &active, 0, 0, 0) &&
        active != 0 && runtime->auxiliary_bindings[bank][action].kind != 0) {
      mask |= 1 << action;
    }
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x0051f120
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
  i32 action;
  i32 active;
  i32 axis;
  i32 button;
  i32 value;
  if (buttons == 0 && axes == 0) {
    return -2;
  }
  if (buttons != 0 && axes != 0) {
    return -3;
  }
  if (buttons != 0) {
    for (action = 0; action < 32; ++action) {
      if (g_inputRemap->GetGameInputInfo(action, &active, &axis, &button,
                                         &value) &&
          button >= 0 && (buttons & (1 << button))) {
        if (buttons & ~(1 << button)) {
          return -4;
        }
        return action;
      }
    }
  } else {
    for (action = 0; action < 32; ++action) {
      i32 a = -1;
      if ((u32)action <= 0x1f) {
        a = g_inputRemap->commands[action].axis;
      }
      if (a >= 0 && (axes & (1 << a))) {
        if (axes & ~(1 << a)) {
          return -5;
        }
        return action;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051f220
i32 GamePadReadBackend(nupad_s *pad, i32 ignored) { return NuPadRead(pad); }

// FUNCTION: LEGOBATMAN 0x0051f230
void Unk_0051f230(void) {}

// FUNCTION: LEGOBATMAN 0x0051f240
i32 Unk_0051f240(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051f250
i32 Unk_0051f250(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051f2e0
extern "C" void NuPadInitPS(NuPad *) {}

// FUNCTION: LEGOBATMAN 0x0051f2f0
extern "C" i32 PcInputKeyboardDeadzone(void) {
  return g_inputRemap->devices[10].alternate_deadzone;
}

// FUNCTION: LEGOBATMAN 0x0051f3a0
extern "C" void SetPadDescriptor(i32 product_id, const u16 *descriptor) {
  if (descriptor == 0) {
    return;
  }
  KNOWNJOYPADMAPPINGS *config = 0;
  /* Scans 24 table slots although the static table holds 15 configs. */
  for (u32 index = 0;
       index < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
       ++index) {
    if (PcStaticInputConfigs[index].product_id == (u32)product_id) {
      config = &PcStaticInputConfigs[index];
      break;
    }
  }
  if (config == 0) {
    return;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axes[index][0] = 10;
    config->axes[index][1] = (u8)descriptor[0];
    config->axes[index][2] = (u8)descriptor[1];
    descriptor += 2;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axis_bindings[index][0] = 0;
    config->axis_bindings[index][1] = 0;
    config->axis_bindings[index][2] = 0;
  }
  for (i32 index = 0; index < 16; ++index) {
    if ((i16)*descriptor != -1) {
      config->buttons[index][0] = 7;
      config->buttons[index][1] = (u8)*descriptor;
    } else {
      config->buttons[index][0] = 0;
      config->buttons[index][1] = 0;
    }
    ++descriptor;
  }
  while ((i16)*descriptor != -1) {
    config->buttons[(i16)descriptor[0]][0] = (u8)descriptor[1];
    config->buttons[(i16)descriptor[0]][1] = (u8)descriptor[2];
    descriptor += 3;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f490
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second,
                                   const u16 *third, const u16 *fourth,
                                   const i8 *order) {
  SetPadDescriptor(3, first);
  SetPadDescriptor(1, second);
  SetPadDescriptor(4, third);
  SetPadDescriptor(2, fourth);
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    i32 index = 0;
    i32 value;
    do {
      value = *order++;
      PcInputActionOrder[index++] = value;
    } while (value >= 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f4f0
extern "C" char *PcInputDeviceName(i32 port) {
  return g_inputRemap->devices[port].name;
}

// FUNCTION: LEGOBATMAN 0x0051f510
extern "C" void PcInputSuppressKeyOne(u8 key) {
  g_inputRemap->FUN_0051c7d0(key);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f260
extern "C" DIMOUSESTATE2 *PcMouseCurrentSample(void) {
  return &((DIMOUSESTATE2 *)&g_unk009cfb24)[PcMouseSampleIndex];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f280
extern "C" DIMOUSESTATE2 *PcMousePreviousSample(void) {
  return &((DIMOUSESTATE2 *)&g_unk009cfb24)[PcMouseSampleIndex ^ 1];
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2a0
extern "C" i32 NuPad_Interface_GetMaxDevices(void) { return 14; }

// TCS layout, from saga-pc gameapi/edtools/edui.h

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2b0
extern "C" void NuPadOpenPS(nupad_s *pad) { pad->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x0051f2c0
void Unk_0051f2c0(void) {}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2d0
extern "C" void NuPadClosePS(nupad_s *pad) { pad->flags &= ~4; }

// FUNCTION: LEGOBATMAN 0x0051f530
void PcInput_SetCtrlStringPlayer(signed char v) { g_pcInputUnk009d02a9 = v; }

// FUNCTION: LEGOBATMAN 0x0051f540
int PcInput_GetCtrlStringPlayer() { return g_pcInputUnk009d02a9; }

// FUNCTION: LEGOBATMAN 0x0051f550
extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
  time /= period;
  return 1.0f - 1.0f / NuPowCached(2.0f, time);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0051e910(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

volatile u8 PcKeyQueueModifiers[256];

volatile u8 PcKeyQueueScanCodes[256];

volatile u8 PcKeyQueueHead;

volatile u8 PcKeyQueueTail;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f590
extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
  i32 current = *value;
  f32 step = (target - current) * rate;
  step += current;
  *value = step;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f5d0
extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
  target -= *value;
  target *= rate;
  *value += target;
}
// GLOBAL: LEGOBATMAN 0x009d02ac
static f32 PcMouseInterpolation;
f32 NuTimeGetFrameTime(void);

// FUNCTION: LEGOBATMAN 0x0051f600
void PcMouseUpdateInterpolation(void) {
  f32 elapsed = NuTimeGetFrameTime();
  PcMouseInterpolation = 1.0f - 1.0f / NuPowCached(2.0f, (f32)(elapsed * 4.0));
}

// FUNCTION: LEGOBATMAN 0x0051f8b0
extern "C" void PcInputSetMouseField(i32 value) {
  g_inputRemap->SetDontForceKeyStrings(value);
}

// FUNCTION: LEGOBATMAN 0x0051f8d0
extern "C" void PcInputSetCapturedPort(i32 port) {
  g_inputRemap->FUN_0051c800(port);
}

// from saga-pc nu2api/PCInput.cpp; captured_port at runtime offset 0x6608
// (PCInput.h)
// FUNCTION: LEGOBATMAN 0x0051f8f0
extern "C" i32 PcInputCapturedPort(void) {
  return g_inputRemap->FUN_0051c810();
}

// FUNCTION: LEGOBATMAN 0x0051f980
extern "C" i32 PcInput_PortIsKeyboard(i32 port) {
  return port >= 10 && port <= 13;
}

// FUNCTION: LEGOBATMAN 0x0051f9a0
extern "C" i32 PcInputIsMouseDevice(i32 port) {
  return port == 10 || port == 12;
}

// FUNCTION: LEGOBATMAN 0x0051f9c0
extern "C" i32 PcInputIsJoystickDevice(i32 port) { return (u32)port <= 9; }

// FUNCTION: LEGOBATMAN 0x0051f9d0
extern "C" i32 PcInput_PortIsUC(i32 port) { return (u32)port <= 3; }

// FUNCTION: LEGOBATMAN 0x0051f9e0
i32 PcInput_HashAuxiliaryBindings() {
  return g_inputRemap->CalcTempBufferCRC();
}

// FUNCTION: LEGOBATMAN 0x0051fa20
extern "C" void PcInputInstallConfig(void *config, i32 port, i32 key,
                                     i32 auxiliary, i32 bank) {
  g_inputRemap->InitCTRLMappingsVariationWithMapping(
      (KNOWNJOYPADMAPPINGS *)config, port, key, auxiliary, bank);
}

// FUNCTION: LEGOBATMAN 0x0051fa50
extern "C" void PcInputStageAuxiliaryConfig(i32 port, i32 bank, i32 key) {
  g_inputRemap->Stage(port, bank, key);
}

// FUNCTION: LEGOBATMAN 0x0051fac0
extern "C" i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary,
                                     i32 bank) {
  if (auxiliary) {
    if (g_inputRemap->auxiliary_bindings[bank][action].kind)
      return 1;
    return 0;
  }
  if (g_inputRemap->devices[port].bindings[action].kind)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051fb00
extern "C" KNOWNJOYPADMAPPINGS *PcInput_FindConfig(u8 mask, i32 port, i32 key) {
  return g_inputRemap->FindKnownCTRLMappingsVariation(mask, port, key);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb20
extern "C" i32 NuKeyGet(u32 *modifiers) {
  i32 scan_code;
  if (PcKeyQueueTail != PcKeyQueueHead) {
    scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
    if (modifiers != NULL) {
      *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
    }
    PcKeyQueueHead = PcKeyQueueHead + 1;
    return scan_code;
  }
  return -1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb80
extern "C" void NuKeyFlush(void) { PcKeyQueueHead = PcKeyQueueTail; }

// GLOBAL: LEGOBATMAN 0x009cfb50
extern u8 g_nuKeyboardPages[0x200];
// GLOBAL: LEGOBATMAN 0x009cff51
extern i8 g_nuKeyboardPageIndex;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb90
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
  if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
    PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
    PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
    PcKeyQueueTail = PcKeyQueueTail + 1;
    return 1;
  }
  return 0;
}

f32 FmvOverlayTimer;
f32 NuTimeGetFrameTime(void);

// The window procedure writes these key states; retail reads each one into a
// register, as a volatile array does.
volatile u8 PcPressedScanCodes[256];

// FUNCTION: LEGOBATMAN 0x0051fbf0
extern "C" void PcKeyDown(i32 scan_code) {
  PcPressedScanCodes[scan_code] = 1;
  i32 modifiers = 0;
  if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
    modifiers = 1;
  }
  if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
    modifiers |= 2;
  }
  if (PcPressedScanCodes[184]) {
    modifiers |= 4;
  }
  switch (scan_code) {
  case 0x1d:
  case 0x2a:
  case 0x36:
  case 0x38:
  case 0x9d:
  case 0xb8:
    return;
  }
  QueueKeyPress(scan_code, modifiers);
}

// FUNCTION: LEGOBATMAN 0x0051fd10
extern "C" void NudxInput_SetMenuInput(i32) {}

// FUNCTION: LEGOBATMAN 0x0051fd20
extern "C" void NudxInput_Clearflags(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd30
void Unk_0051fd30(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd40
void Unk_0051fd40(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd50
// from saga-pc nu2api/PCInput.cpp
extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
  if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
    return 0;
  }
  if (nu_keyboard_no_key_state == 0) {
    FmvOverlayTimer = 0.5f;
    nu_keyboard_no_key_state = 1;
    return 1;
  }
  FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
  if (FmvOverlayTimer <= 0.0f) {
    FmvOverlayTimer += 0.125;
    if (FmvOverlayTimer <= 0.0f) {
      FmvOverlayTimer = 0.0f;
    }
    return 1;
  }
  return 0;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe00
extern "C" i32 NuKeyboard(i32 key) {
  return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe20
i32 NuKeyboard_db(i32 key) {
  i32 page = g_nuKeyboardPageIndex;
  u8 current = g_nuKeyboardPages[(page << 8) + key];
  if (current != 0 &&
      (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051fe60
i32 NuKeyboardGetPreviousKeyIndex(void) { return g_unk009cff90; }

// FUNCTION: LEGOBATMAN 0x0051fe70
i32 NuKeyboardGetKeyIndex(void) { return nu_keyboard_key_index; }

// GLOBAL: LEGOBATMAN 0x009d02b0
static i32 PcKeyboardPressedKey = 0;
// GLOBAL: LEGOBATMAN 0x009d02b4
static i32 PcKeyboardPreviousKey = 0;
// GLOBAL: LEGOBATMAN 0x009d02b8
static i32 PcKeyboardHeldKey = 0;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe80
void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
  i8 page = g_nuKeyboardPageIndex;
  i32 i;
  PcKeyboardPreviousKey = PcKeyboardHeldKey;
  if (g_nuKeyboardPages[page * 0x100 + PcKeyboardHeldKey] == 0) {
    PcKeyboardHeldKey = 0;
  }
  for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
    if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[page * 0x100 + i] != 0 &&
        i != PcKeyboardPreviousKey) {
      PcKeyboardHeldKey = i;
      break;
    }
  }
  PcKeyboardPressedKey =
      PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
  if (shift != NULL) {
    *shift = g_nuKeyboardPages[page * 0x100 + 0x2a] != 0 ||
             g_nuKeyboardPages[page * 0x100 + 0x36] != 0;
  }
  if (key != NULL) {
    *key = PcKeyboardHeldKey;
  }
  if (pressed != NULL) {
    *pressed = PcKeyboardPressedKey;
  }
  *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// GLOBAL: LEGOBATMAN 0x009d01a8
extern volatile u8 PcPressedScanCodes[256];
//  from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ff50
extern "C" void PcKeyUp(i32 scan_code) { PcPressedScanCodes[scan_code] = 0; }

extern char **g_unk0094aa98;
// FUNCTION: LEGOBATMAN 0x0051ff60
extern "C" iptr PcInput_GetValue_0051ff60() { return ((iptr)g_unk0094aa98); }

extern i32 (*PcInputCommandFilter)(i32, i32);

// FUNCTION: LEGOBATMAN 0x0051ff70
void PcInput_SetValue_0051ff70(iptr v) { (*(iptr *)&PcInputCommandFilter) = v; }

// FUNCTION: LEGOBATMAN 0x0051ff80
extern "C" iptr PcInput_GetValue_0051ff80() {
  return (*(iptr *)&PcInputCommandFilter);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ff90
i32 InputRemapClass::KeyboardPortFor(i32 port, i32 index) {
  if (port >= 10 && port <= 13) {
    if (index != captured_port) {
      ++port;
    }
    if (index >= 0) {
      port += index * 2;
    }
  }
  return port;
}

#ifdef _MSC_VER
extern "C" int sprintf(char *, const char *, ...);
#else
#include <stdio.h>
#endif
extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix,
                                    i32 use_user_folder, const char *mode);

// FUNCTION: LEGOBATMAN 0x0051ffc0
void InputRemapClass::DebugSaveMappingAsText(char *dir,
                                             KNOWNJOYPADMAPPINGS *m) {
  char name[0x40];
  char path[0x400];
  char text[0x800];
  if (m->name[0] != 0) {
    FILE *f;
    MakeControllerName(m->name, name);
    sprintf(path, "%s%s_v%d.txt", dir, name, m->key);
    f = (FILE *)PcOpenPlatformFile(path, "", 0, "w");
    if (f != 0) {
      DebugGenMappingText(text, m);
      i32 len = NuStrLen(text);
      fwrite(text, len, 1, f);
      fclose(f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00520090
void InputRemapClass::ReGenMapping(i32 port, KNOWNJOYPADMAPPINGS *config) {
  ReGenMappingStorage(port, config, 0, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x005200b0
KNOWNJOYPADMAPPINGS *InputRemapClass::FindKnownCTRLMappings(u8 mask, i32 port) {
  return FindKnownCTRLMappingsVariation(mask, port, 0);
}

// FUNCTION: LEGOBATMAN 0x005200d0
void InputRemapClass::InitCTRLMappingsVariation(u8 mask, i32 port, i32 key,
                                                i32 auxiliary,
                                                i32 auxiliary_port,
                                                i32 fallback) {
  KNOWNJOYPADMAPPINGS *config = FindKnownCTRLMappingsVariation(mask, port, key);
  if (config == 0) {
    if (!fallback) {
      return;
    }
    config = FindKnownCTRLMappingsVariation(mask, port, -1);
    if (config == 0) {
      return;
    }
  }
  InitCTRLMappingsVariationWithMapping(config, port, config->key, auxiliary,
                                       auxiliary_port);
}

// FUNCTION: LEGOBATMAN 0x00520120
i32 InputRemapClass::InputCanBeSet(i32 bank, i32 bank_count, i32 kind,
                                   i32 value) {
  i32 port;
  const char *key;
  i32 blocked;
  const i8 *order;
  PC_INPUT_BINDING *bindings;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (!PcInput_PortIsKeyboard(port)) {
    return 1;
  }
  if (kind == 7) {
    key = blocked_keys;
    while ((blocked = *key++) != 0) {
      if (value == blocked) {
        return 0;
      }
    }
  }
  for (other = 0; other < bank_count; ++other) {
    port = auxiliary_ports[other];
    if (other != bank) {
      if (port != -1 && port >= 10 && port <= 13) {
        bindings = auxiliary_bindings[other];
        if (PcInputActionOrder[0] >= 0) {
          order = PcInputActionOrder;
          while ((action = *order++) >= 0) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        } else {
          for (action = 0; action < 32; ++action) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520480
i32 InputRemapClass::SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
  KNOWNJOYPADMAPPINGS *config = NULL;
  i32 search_key = key;
  for (i32 attempt = 0; attempt < 3; ++attempt) {
    config = FindKnownCTRLMappingsVariation(3, port, search_key);
    if (config != NULL) {
      break;
    }
    if (++search_key == 3) {
      search_key = 0;
    }
  }
  InitCTRLMappingsVariationWithMapping(config, port, key, auxiliary_index >= 0,
                                       auxiliary_index);
  if (auxiliary_index >= 0 && (u32)(port - 10) <= 3) {
    i32 ports[4];
    for (i32 device = 0; device < 3; ++device) {
      ports[device] = NuPadGetPort(device);
    }
    if (ClearInputsIfUsedInOtherVariations(auxiliary_index, 4)) {
      config = NULL;
    }
  }
  return config != NULL;
}

// FUNCTION: LEGOBATMAN 0x00520530
u8 InputRemapClass::MappingIsGood(i32 port, i32 player_index) {
  i32 ports[4];
  for (i32 bank = 0; bank < 3; ++bank) {
    if (bank == player_index) {
      continue;
    }
    i32 linked_port = ports[bank] = NuPadGetPort(bank);
    if (linked_port < 0) {
      continue;
    }
    auxiliary_ports[bank] = linked_port;
    NuMemCpy(auxiliary_bindings[bank], devices[linked_port].bindings,
             sizeof(auxiliary_bindings[bank]));
  }
  KNOWNJOYPADMAPPINGS *config = NULL;
  ports[player_index] = port;
  i32 search_key = player_index;
  for (i32 attempt = 0; attempt < 3; ++attempt) {
    config = FindKnownCTRLMappingsVariation(3, port, search_key);
    if (config != NULL) {
      break;
    }
    if (++search_key == 3) {
      search_key = 0;
    }
  }
  if (config == NULL) {
    return 0;
  }
  InitCTRLMappingsVariationWithMapping(config, port, player_index, 1,
                                       player_index);
  return ClearInputsIfUsedInOtherVariations(player_index, 3) ? 0 : 1;
}

// FUNCTION: LEGOBATMAN 0x005205f0
i32 InputRemapClass::AreAllInputsAvailable(i32 key, i32 port) {
  return SafeGetMapping(port, key, key);
}

// FUNCTION: LEGOBATMAN 0x00520610
void InputRemapClass::ClearInputsInOtherVariations(i32 bank, i32 bank_count) {
  PC_INPUT_BINDING *source;
  PC_INPUT_BINDING *target;
  i32 port;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (port < 10 || port > 13) {
    return;
  }
  source = auxiliary_bindings[bank];
  for (other = 0; other < bank_count; ++other) {
    if (other != bank) {
      port = auxiliary_ports[other];
      if (port >= 10 && port <= 13) {
        target = auxiliary_bindings[other];
        for (action = 0; action < 32; ++action) {
          if (source[action].value == target[action].value &&
              source[action].kind == target[action].kind) {
            target[action].value = 0;
            target[action].kind = 0;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00520b40
i32 InputRemapClass::ReadKeyBoard() {
  if (!keyboard_polled) {
    keyboard_polled = 1;
    keyboard_state = nu_keyboard_owner.ReadKey();
  }
  return 1;
}

// After saga-pc nu2api/PCInput.h; LB1 offsets confirmed
// against the disassembly of the members below.

#define PC_BINDING_NONE 0
#define PC_BINDING_JOYSTICK_BUTTON 1
#define PC_BINDING_JOYSTICK_AXIS 2
#define PC_BINDING_JOYSTICK_AXIS_REVERSED 3
#define PC_BINDING_MOUSE_BUTTON 4
#define PC_BINDING_MOUSE_AXIS 5
#define PC_BINDING_MOUSE_AXIS_REVERSED 6
#define PC_BINDING_KEY 7
#define PC_INPUT_DEVICE_NONE 0
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE1 1
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE2 2
#define PC_INPUT_DEVICE_KEYBOARD1 3
#define PC_INPUT_DEVICE_KEYBOARD2 4
#define PC_INPUT_DEVICE_DIRECTINPUT 5
#define PC_INPUT_DEVICE_XINPUT 6

f32 PcInputAspectRatio(void);
// GLOBAL: LEGOBATMAN 0x0094ba00
const char *PcInputBindingKindNames[14] = {
    "NOTSET",        "PADDIGITAL",    "PADANALOGUEPOS",  "PADANALOGUENEG",
    "MOUSEDIGITAL",  "MOUSEMOVEPOS",  "MOUSEMOVENEG",    "KEYDIGITAL",
    "KEYDIGITALPOS", "KEYDIGITALNEG", "KEYANALOGUEPAIR", "PADANALOGUEPAIR",
    "FORCEDMOUSEX",  "FORCEDMOUSEY"};
// GLOBAL: LEGOBATMAN 0x0094ba38
char PcInputPovBits[8] = {1, 3, 2, 6, 4, 12, 8, 9};

// GLOBAL: LEGOBATMAN 0x009cff68
f32 PcMouseAxisIdle[3];
// GLOBAL: LEGOBATMAN 0x009cff9c
static i32 PcMouseCurrentAngle;
// GLOBAL: LEGOBATMAN 0x009cffa0
static i32 PcMouseTargetAngle;
// GLOBAL: LEGOBATMAN 0x009cffa4
static f32 PcMouseRadius;
// FUNCTION: LEGOBATMAN 0x00520b70
i32 InputRemapClass::ReadMouse() {
  if (!(nu_keyboard_device_flags & 1) && !mouse_polled) {
    i32 button_count =
        nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons
            ? nu_keyboard_owner.mouse_buttons
            : 0;
    mouse_polled = 1;
    const DIMOUSESTATE2 *state = nu_keyboard_owner.ReadMouse();
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
    if (state != NULL) {
      f32 multiplier = (f32)devices[10].alternate_deadzone * 2.0f;
      multiplier *= multiplier;
      mouse.current[0] = state->lX;
      mouse.current[1] = state->lY;
      mouse.current[2] = state->lZ;
      if (first_mouse) {
        first_mouse = 0;
        mouse.accumulated[0] = 0;
        mouse.previous[0] = mouse.current[0];
        mouse.accumulated[1] = 0;
        mouse.previous[1] = mouse.current[1];
        mouse.accumulated[2] = 0;
        mouse.previous[2] = mouse.current[2];
        mouse.position[0] = 0.5f;
        mouse.position[1] = 0.5f;
      }
      f32 change = mouse.current[0] - mouse.previous[0];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[0] = multiplier * change;
      change = mouse.current[1] - mouse.previous[1];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[1] = multiplier * change;
      change = mouse.current[2] - mouse.previous[2];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[2] = change;
      mouse.accumulated[0] += mouse.delta[0] * 0.00390625;
      mouse.accumulated[1] += mouse.delta[1] * 0.00390625;
      mouse.accumulated[2] += mouse.delta[2];
      f32 reciprocal = 1.0f / PcInputAspectRatio();
      mouse.position[0] += mouse.delta[0] * reciprocal * 7.62939453125e-6;
      mouse.position[1] += mouse.delta[1] * 7.62939453125e-6;
      if (mouse.position[0] < 0.0f) {
        mouse.position[0] = 0.0f;
      } else if (mouse.position[0] > 1.0f) {
        mouse.position[0] = 1.0f;
      }
      if (mouse.position[1] < 0.0f) {
        mouse.position[1] = 0.0f;
      } else if (mouse.position[1] > 1.0f) {
        mouse.position[1] = 1.0f;
      }
      u32 previous = mbuttons;
      mbuttons = 0;
      for (i32 button = 0; button < button_count; ++button) {
        if (mouse.buttons[button]) {
          mbuttons |= 1u << button;
        }
      }
      PcMousePressedMask = (mbuttons ^ previous) & mbuttons;
      memset(mouse.buttons, 0, 8);
      NuMemCpy(mouse.buttons, (void *)state->rgbButtons, button_count);
      return 1;
    }
    memset(mouse.buttons, 0, sizeof(mouse.buttons));
    mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] =
        mouse.delta[0] = mouse.delta[1] = mouse.delta[2] = 0.0f;
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00521550
u32 InputRemapClass::GetMenuKeys(i32 port, u32 buttons) {
  if (PcInput_PortIsKeyboard(port)) {
    buttons = 0;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x1c]) {
    buttons |= 0x40;
  }
  if (mouse.buttons[0]) {
    buttons |= 0x40;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x9c]) {
    buttons |= 0x40;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x39]) {
    buttons |= 0x40;
  }
  if (mouse.buttons[2]) {
    buttons |= 0x40;
  }
  if (!suppress_key_1) {
    if (PcInput_PortIsKeyboard(port)) {
      buttons &= ~0x800;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 1]) {
      buttons |= 0x20;
    }
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xe]) {
    buttons |= 0x20;
  }
  if (mouse.buttons[1]) {
    buttons |= 0x20;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3b]) {
    buttons |= 0x80;
  }
  u32 result = buttons;
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3c]) {
    result |= 0x10;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcd]) {
    result |= 0x2000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcb]) {
    result |= 0x8000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xd0]) {
    result |= 0x4000;
  }
  if (mouse.delta[2] < 0.0f) {
    result |= 0x4000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xc8]) {
    result |= 0x1000;
  }
  if (mouse.delta[2] > 0.0f) {
    result |= 0x1000;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00521940
void InputRemapClass::ScanRemainingPorts() {
  if (action_mask == 0) {
    return;
  }
  if (!keyboard_polled) {
    keyboard_polled = 1;
    keyboard_state = nu_keyboard_owner.ReadKey();
  }
  ReadMouse();
  for (i32 port = 0; port < 14; ++port) {
    if (!(action_mask & (1u << port))) {
      u32 mask = 1u << port;
      read_mask |= mask;
      action_mask &= ~mask;
      i32 valid = ReadJoyPad(port, &raw_sample);
      if (valid || (u32)(port - 10) <= 3) {
        ScanPort(port);
      }
    }
  }
}

// saga-pc InputRemapClass (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingDevice {
  char pad0[0x6e];
  PC_INPUT_BINDING bindings[32];
  char pad0ee[0x17c - 0x6e - 0x80];
};

struct TextLabels005219d0 {
  char *indexed_names[4];      // 0x00
  char *button_prefix;         // 0x10
  char *axis_negative;         // 0x14
  char *axis_positive;         // 0x18
  char *axis_format;           // 0x1c
  char *axis_names[29];        // 0x20
  char *direction_positive[3]; // 0x94
  char *direction_negative[3]; // 0xa0
  char *hat_names[3];          // 0xac
  char *hat_format;            // 0xb8
  char *unknown_name;          // 0xbc
};
// GLOBAL: LEGOBATMAN 0x009cff88
extern void (*g_unk009cff88)(i32 code, char *text);
TextLabels005219d0 *g_unk009cfb1c;
TextLabels005219d0 *g_unk009cfae8;
// GLOBAL: LEGOBATMAN 0x0094aaa0
u8 g_unk0094aaa0[24] = {0,   0,   0,   0,   0,  0, 0,  0,
                        200, 205, 208, 203, 60, 1, 28, 59};
// GLOBAL: LEGOBATMAN 0x0094ba50
i8 g_unk0094ba50[16] = {24, 23, 25, 22, 26, 27, 33, 32, 30, 31};
// GLOBAL: LEGOBATMAN 0x0094ba40
i8 g_unk0094ba40[16] = {14, 15, 16, 17, 0,  0,  18, 19,
                        20, 21, 0,  0,  28, 28, 29, 29};
extern char **g_unk0094aa98;
#ifdef _MSC_VER
extern "C" int sprintf(char *, const char *, ...);
#else
#include <stdio.h>
#endif

// FUNCTION: LEGOBATMAN 0x005219d0
i32 InputRemapClass::MakeCtrlStringEx(i32 device, i32 button, char *destination,
                                      i32 custom, i32 custom_index,
                                      i32 use_callback, i32 alternate_labels,
                                      char *delimiters) {
  i32 open = 0;
  i32 close = 0;
  char name[16];
  if (button >= 256) {
    if (g_unk009cff88 != NULL) {
      g_unk009cff88(button, destination);
    } else {
      NuStrCpy(destination, "GFX?");
    }
    return 1;
  }
  TextLabels005219d0 *labels =
      alternate_labels == 0 ? g_unk009cfb1c : g_unk009cfae8;
  i32 simple = device < 4;
  if (delimiters != NULL && delimiters[0] != 0 && delimiters[1] != 0) {
    open = delimiters[0];
    close = delimiters[1];
    if (open != 0) {
      *destination++ = (char)open;
    }
  }
  i32 type;
  i32 value;
  if (custom != 0) {
    type = auxiliary_bindings[custom_index][button].kind;
    value = auxiliary_bindings[custom_index][button].value;
  } else {
    simple = device < 4;
    type = devices[device].bindings[button].kind;
    value = devices[device].bindings[button].value;
  }
  if (keyboard_ui_override != 0 && mouse.custom_bindings_active == 0 &&
      ((u32)(device - 10) <= 3 || device < 0) && g_unk0094aaa0[button] > 0) {
    type = PC_BINDING_KEY;
    value = g_unk0094aaa0[button];
  }
  i32 expected = 2;
  switch (type) {
  case PC_BINDING_JOYSTICK_BUTTON: {
    *destination = 0;
    if (simple != 0) {
      if (g_unk009cff88 != NULL && use_callback != 0) {
        g_unk009cff88(value, name);
        if (name[0] != 0) {
          if (open != 0) {
            --destination;
          }
          NuStrCpy(destination, name);
          return 1;
        }
      }
      if (value <= 10) {
        NuStrCpy(destination, labels->indexed_names[g_unk0094ba50[value]]);
        break;
      }
    }
    if ((u32)(value - 128) <= 3) {
      NuStrCpy(destination, labels->indexed_names[value - 128]);
    } else {
      sprintf(destination, "%s %d", labels->button_prefix, value + 1);
    }
    break;
  }
  case PC_BINDING_JOYSTICK_AXIS_REVERSED:
    expected = 1;
  case PC_BINDING_JOYSTICK_AXIS: {
    if (value < 0) {
      break;
    }
    PC_INPUT_COMMAND *command = &commands[button];
    if (command->active == 3 && type == PC_BINDING_JOYSTICK_AXIS) {
      expected = 3;
    }
    if (simple != 0 && value < 8) {
      char text[5] = "";
      value *= 2;
      if (command->active == expected) {
        ++value;
      }
      void (*callback)(i32, char *) = g_unk009cff88;
      *destination = 0;
      if (callback != NULL) {
        if (value == 13 || value == 14) {
          callback(11, text);
        } else if (value == 15 || value == 12) {
          callback(10, text);
        }
        if (text[0] != 0) {
          if (open != 0) {
            --destination;
          }
          NuStrCpy(destination, text);
          return 1;
        }
      }
      NuStrCpy(destination, labels->indexed_names[g_unk0094ba40[value]]);
    } else if (value < 6) {
      if (command->active == expected) {
        sprintf(destination, "%s %s", labels->axis_names[value],
                labels->axis_positive);
      } else {
        sprintf(destination, "%s %s", labels->axis_names[value],
                labels->axis_negative);
      }
    } else {
      i32 reversed = NuLanguageGet() == 0x10;
      if (command->active == expected) {
        if (reversed == 0) {
          sprintf(destination, labels->axis_format, value,
                  labels->axis_positive);
        } else {
          sprintf(destination, labels->axis_format, labels->axis_positive,
                  value);
        }
      } else {
        if (reversed == 0) {
          sprintf(destination, labels->axis_format, value,
                  labels->axis_negative);
        } else {
          sprintf(destination, labels->axis_format, labels->axis_negative,
                  value);
        }
      }
    }
    break;
  }
  case 12:
    if (commands[button].active == 1) {
      NuStrCpy(destination, labels->direction_positive[0]);
    } else {
      NuStrCpy(destination, labels->direction_negative[0]);
    }
    break;
  case 13:
    if (commands[button].active == 1) {
      NuStrCpy(destination, labels->direction_positive[1]);
    } else {
      NuStrCpy(destination, labels->direction_negative[1]);
    }
    break;
  case PC_BINDING_MOUSE_BUTTON:
    if ((u32)value <= 2) {
      NuStrCpy(destination, labels->hat_names[value]);
    } else {
      sprintf(destination, labels->hat_format, value + 1);
    }
    break;
  case PC_BINDING_MOUSE_AXIS_REVERSED:
    if ((u32)value <= 2) {
      if (commands[button].active == 2 || commands[button].active == 3) {
        NuStrCpy(destination, labels->direction_positive[value]);
      } else {
        NuStrCpy(destination, labels->direction_negative[value]);
      }
    }
    break;
  case PC_BINDING_MOUSE_AXIS:
    if ((u32)value <= 2) {
      if (commands[button].active == 2 || commands[button].active == 3) {
        NuStrCpy(destination, labels->direction_negative[value]);
      } else {
        NuStrCpy(destination, labels->direction_positive[value]);
      }
    }
    break;
  case PC_BINDING_KEY:
  case 8:
  case 9:
    if (value >= 1) {
      NuStrCpy(destination, g_unk0094aa98[value]);
    }
    break;
  default:
    NuStrCpy(destination, labels->unknown_name);
    break;
  }
  if (close != 0) {
    i32 length = NuStrLen(destination);
    destination[length] = (char)close;
    destination[length + 1] = 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00521f00
void InputRemapClass::AddGameInput(i32 a, i32 b, i32 c, u16 d) {
  if (shutdown_state < 32) {
    SetGameInput(shutdown_state, a, b, c, d);
    shutdown_state++;
  }
}

// FUNCTION: LEGOBATMAN 0x00521f40
void InputRemapClass::PadSetInput(i32 action, i32 port, i32 kind, i32 value,
                                  i32 unused, i32 auxiliary, i32 bank,
                                  u32 excluded) {
  PC_INPUT_BINDING *bindings;
  i32 simple;
  if (auxiliary) {
    simple = (u32)port <= 3;
    bindings = auxiliary_bindings[bank];
  } else {
    simple = (u32)port <= 3;
    bindings = devices[port].bindings;
  }
  i32 active = commands[action].active;
  i32 positive;
  i32 negative;
  if (kind == 5 || kind == 6) {
    positive = 5;
    negative = 6;
  } else {
    positive = 2;
    negative = 3;
  }
  // GLOBAL: LEGOBATMAN 0x009d02bc
  static u8 axis_remap[16] = {
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      (u8)positive,
      (u8)positive,
      (u8)negative,
      (u8)negative,
      0,
      0,
  };
  if (kind != positive && kind != negative) {
    for (i32 i = 0; i < 32; ++i) {
      if (bindings[i].kind == kind && bindings[i].value == value &&
          !(excluded & (1u << i))) {
        bindings[i].kind = 0;
        bindings[i].value = 0;
      }
    }
    bindings[action].value = (u16)value;
    bindings[action].kind = (u8)kind;
    return;
  }
  if (active == 3) {
    bindings[action].kind = (u8)kind;
    bindings[action].value = (u16)value;
    for (i32 i = 0; i < 32; ++i) {
      if (i != action &&
          (bindings[i].kind == positive || bindings[i].kind == negative) &&
          bindings[i].value == value) {
        i32 index = 0;
        if (kind == positive) {
          index = 4;
        }
        if (bindings[i].kind == positive) {
          index += 2;
        }
        // Exact, but this spelling is a guess: the tests inside the first arm
        // never pass; their blocks keep the commands[i] pointer in memory.
        if (commands[i].active == 2) {
          ++index;
          if (commands[i].active >= 3) {
            if (commands[i].active == 3) {
              index += 8;
            }
          }
        } else if (commands[i].active == 3) {
          index += 8;
        }
        bindings[i].kind = axis_remap[index];
        if (bindings[i].kind != 0) {
          bindings[i].value = (u16)value;
        } else {
          bindings[i].value = 0;
        }
      }
    }
    return;
  }
  if ((kind == positive && active == 2) || (kind == negative && active == 1)) {
    kind = positive;
  } else {
    kind = negative;
  }
  for (i32 i = 0; i < 32; ++i) {
    if ((bindings[i].kind == positive || bindings[i].kind == negative) &&
        bindings[i].value == value && !(excluded & (1u << i))) {
      bindings[i].kind = 0;
      bindings[i].value = 0;
    }
  }
  i32 axis = commands[action].axis;
  if (axis < 0) {
    return;
  }
  // Exact, but this spelling is a guess: the test of active stands in both
  // arms and is merged again; the extra reads give active the lower slot.
  if (simple) {
    if (value == 6 || value == 7) {
      bindings[action].value = (u16)value;
      bindings[action].kind = (u8)kind;
      return;
    }
    if (active != 2 && active != 1) {
      return;
    }
  } else if (active != 2 && active != 1) {
    return;
  }
  for (i32 i = 0; i < 32; ++i) {
    if ((commands[i].active == 2 || commands[i].active == 1) &&
        commands[i].axis == axis) {
      bindings[i].kind = (u8)kind;
      bindings[i].value = (u16)value;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522220
void CD3DInput::Release() {
  if (g_inputRemap == NULL) {
    return;
  }
  DEVICEPORT *devices = g_inputRemap->devices;
  if (keyboard != NULL) {
    keyboard->Unacquire();
    if (keyboard != NULL) {
      keyboard->Release();
      keyboard = NULL;
    }
  }
  for (u16 index = 10; index < 14; ++index) {
    devices[index].device = NULL;
  }
  for (i32 index = 4; index < 14; ++index) {
    if (devices[index].device != NULL) {
      devices[index].device->Unacquire();
      if (devices[index].device != NULL) {
        devices[index].device->Release();
        devices[index].device = NULL;
      }
    }
    devices[index].kind = 0;
    devices[index].capabilities_valid = 0;
  }
  if (mouse != NULL) {
    mouse->Unacquire();
    mouse->Release();
    mouse = NULL;
  }
  if (factory != NULL) {
    factory->Release();
    factory = NULL;
  }
  delete g_inputRemap;
}

// FUNCTION: LEGOBATMAN 0x00522300
extern "C" i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind,
                                       i32 *value, i32 skip_active) {
  InputRemapClass *runtime = g_inputRemap;
  runtime->action_mask = (u32)-1;
  i32 selected_kind = 0;
  i32 selected_value;
  i32 port;
  for (port = 0; port < 14; ++port) {
    if ((skip_active && runtime->mouse.port_activity[port]) ||
        (excluded & (1u << port))) {
      continue;
    }
    if ((u32)(port - 10) <= 3) {
      if ((kinds & 16) && runtime->staged_capture[port].kind[0]) {
        selected_kind = runtime->staged_capture[port].kind[0];
        selected_value = runtime->staged_capture[port].value[0];
        break;
      }
      if ((kinds & 8) && runtime->staged_capture[port].kind[1]) {
        selected_kind = runtime->staged_capture[port].kind[1];
        selected_value = runtime->staged_capture[port].value[1];
        break;
      }
      if ((kinds & 4) && runtime->staged_capture[port].kind[2]) {
        selected_kind = runtime->staged_capture[port].kind[2];
        selected_value = runtime->staged_capture[port].value[2];
        break;
      }
    } else {
      if ((kinds & 2) && runtime->staged_capture[port].kind[0]) {
        selected_kind = runtime->staged_capture[port].kind[0];
        selected_value = runtime->staged_capture[port].value[0];
        break;
      }
      if ((kinds & 1) && runtime->staged_capture[port].kind[2]) {
        selected_kind = runtime->staged_capture[port].kind[2];
        selected_value = runtime->staged_capture[port].value[2];
        break;
      }
    }
  }
  if (selected_kind) {
    if (kind != NULL) {
      *kind = selected_kind;
    }
    if (value != NULL) {
      *value = selected_value;
    }
    return port;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005223f0
void PcInputForward521f40(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h) {
  g_inputRemap->PadSetInput(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522430
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind,
                                           i32 value, i32 unused, i32 auxiliary,
                                           i32 bank, u32 excluded) {
  InputRemapClass *runtime = g_inputRemap;
  i32 command_button;
  for (i32 action = 0; action < 32; ++action) {
    runtime->GetGameInputInfo(action, NULL, NULL, &command_button, NULL);
    if (command_button == button) {
      ((InputRemapClass *)runtime)
          ->PadSetInput(action, port, kind, value, unused, auxiliary, bank,
                        excluded);
      return;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x005224a0
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port,
                                         i32 kind, i32 value, i32 unused,
                                         i32 auxiliary, i32 bank,
                                         u32 excluded) {
  InputRemapClass *runtime = g_inputRemap;
  i32 command_active;
  i32 command_axis;
  for (i32 action = 0; action < 32; ++action) {
    runtime->GetGameInputInfo(action, &command_active, &command_axis, NULL,
                              NULL);
    if (command_axis == axis && command_active == active) {
      ((InputRemapClass *)runtime)
          ->PadSetInput(action, port, kind, value, unused, auxiliary, bank,
                        excluded);
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522520
extern "C" void NuKeyboardRead(void) { g_inputRemap->ReadKeyBoard(); }

// FUNCTION: LEGOBATMAN 0x00522550
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port) {
  if ((u32)(port - 10) <= 3) {
    return 0;
  }
  return g_inputRemap->devices[port].deadzone;
}

// FUNCTION: LEGOBATMAN 0x00522610
extern "C" void NuPadSetMotorsPS(i32 port, i32 motor0, i32 motor1) {
  DEVICEPORT *device = &g_inputRemap->devices[port];
  if (port >= 0 && port < 4) {
    XINPUT_VIBRATION vibration;
    vibration.wLeftMotorSpeed = device->left_trigger * motor1 / 256;
    if (motor0 != 0) {
      motor0 = 1;
    }
    vibration.wRightMotorSpeed = device->right_trigger * motor0;
    XInputSetState(port, &vibration);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x00522670
extern "C" i32 PcInputPlayerOnPadPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 0 && port <= 3;
}

// FUNCTION: LEGOBATMAN 0x0051f900
extern "C" void PcInput_DisableAllKeyboards(void) {
  for (i32 port = 10; port < 14; ++port) {
    g_inputRemap->SetActionKeysActive(port, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f920
extern "C" void PcInputSetBlockedKeys(const char *keys) {
  g_inputRemap->SetReservedKeyList(keys);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f940
extern "C" i32 PcInputXInputBackPressed(void) {
  InputRemapClass *state = g_inputRemap;
  for (i32 i = 0; i <= 3; ++i) {
    if (state->devices[i].kind == PC_INPUT_DEVICE_XINPUT &&
        state->devices[i].back_pressed != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051f9f0
extern "C" i32 PcInputMixConfigurationHash(i32 a, i32 b) {
  return ((a & 0x80000000 ? a * 2 + 1 : a * 2) ^ b) ^ 0x12345678;
}

// FUNCTION: LEGOBATMAN 0x00522580
extern "C" i32 PcInputAlternateDeadzone(i32 port) {
  if ((u32)(port - 10) > 3) {
    return 0;
  }
  return g_inputRemap->devices[port].alternate_deadzone;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f300
extern "C" void PcInputSetKeyboardDeadzone(i32 value) {
  if (value < 1) {
    value = 1;
  } else if (value > 10) {
    value = 10;
  }
  g_inputRemap->devices[10].alternate_deadzone = value;
}

// The flags are a dword in the original (these setters store 4 bytes); the u8
// declaration is shared with the PCSettingsManager code below.
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f340
extern "C" void NuKeyboardEnableAllDevices(void) {
  nu_keyboard_device_flags = 7;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f350
extern "C" void NuKeyboardEnableKeyboardMouse(void) {
  nu_keyboard_device_flags = 3;
}

// FUNCTION: LEGOBATMAN 0x0051f360
void Unk_0051f360(void) { nu_keyboard_device_flags = 0; }

// GLOBAL: LEGOBATMAN 0x009cff60
extern i32 g_unk009cff60;

// FUNCTION: LEGOBATMAN 0x0051f370
extern "C" void TextInputSetKeyboardOverride(i32 value) {
  g_inputRemap->SetMenuMapping(value);
}

// FUNCTION: LEGOBATMAN 0x00522690
extern "C" i32 PcInputPadButtonName(i32 player, i32 button, char *destination,
                                    i32, i32, i32 use_callback,
                                    i32 alternate_labels, char *delimiters) {
  InputRemapClass *manager = g_inputRemap;
  i32 port = NuPadGetPort(player);
  return manager->MakeCtrlStringEx(port, button, destination, 0, 0,
                                   use_callback, alternate_labels, delimiters);
}

// FUNCTION: LEGOBATMAN 0x005226d0
extern "C" void FUN_005226d0(i32 bank, i32 bank_count) {
  g_inputRemap->ClearInputsInOtherVariations(bank, bank_count);
}

// FUNCTION: LEGOBATMAN 0x005226f0
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
  if (port < 10) {
    return port;
  }
  if (port >= 14) {
    return port;
  }
  if (slot != g_inputRemap->FUN_0051c810()) {
    port++;
  }
  if (slot >= 0) {
    port += slot * 2;
  }
  return port;
}

static inline DEVICEPORT *PcInputDevice(i32 port) {
  return &g_inputRemap->devices[port];
}

// FUNCTION: LEGOBATMAN 0x005225b0
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
  DEVICEPORT *device = PcInputDevice(port);
  if ((u32)(port - 10) > 3) {
    device->deadzone = value;
  } else {
    device->deadzone = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005225e0
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
  DEVICEPORT *device = PcInputDevice(port);
  if ((u32)(port - 10) <= 3) {
    device->alternate_deadzone = value;
  } else {
    device->alternate_deadzone = 0;
  }
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e1c0
void InputRemapClass::SetReservedKeyList(const char *keys) {
  blocked_keys[0] = 0;
  if (keys != NULL) {
    NuStrCpy(blocked_keys, keys);
  }
}

// FUNCTION: LEGOBATMAN 0x0051e1e0
i32 InputRemapClass::PadInputUsed(i32 port, i32 kind, i32 value) {
  for (i32 action = 0; action < 32; ++action) {
    if (devices[port].bindings[action].kind == kind &&
        devices[port].bindings[action].value == value) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051df90
void InputRemapClass::ClearGameInputs() {
  for (i32 i = 0; i < 32; i++) {
    commands[i].active = 0;
    commands[i].button = -1;
    commands[i].axis = -1;
    commands[i].value = 0;
  }
  shutdown_state = 0;
}

// FUNCTION: LEGOBATMAN 0x00522720
extern "C" void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
  InputRemapClass *state;
  i32 i;
  i32 recognized;

  state = g_inputRemap;
  recognized = 0;
  for (i = 0; i < count; ++i) {
    i32 key;
    key = keys[i];
    if ((u32)(key - 10) <= 3) {
      recognized = 1;
      state->devices[key].action_keys_active = 1;
    }
  }
  if (!recognized) {
    i32 key = 10;
    if (state->captured_port != 0) {
      key = 11;
    }
    state->devices[key].action_keys_active = 1;
  }
}

BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *);
// GLOBAL: LEGOBATMAN 0x009cff8c
static i32 PcXInputDeviceCount = 0;

// FUNCTION: LEGOBATMAN 0x005227b0
void PcInput_Call520530(i32 a, i32 b) { g_inputRemap->MappingIsGood(a, b); }

// FUNCTION: LEGOBATMAN 0x00522790
char PcInput_SelectConfiguration(i32 a, i32 b, i32 c) {
  return g_inputRemap->SafeGetMapping(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x005227d0
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
  return g_inputRemap->InputCanBeSet(bank, bank_count, kind, value);
}

// FUNCTION: LEGOBATMAN 0x005227f0
extern "C" void PcInputEndFrame(void) { g_inputRemap->EndFrame(); }

// FUNCTION: LEGOBATMAN 0x00522830
void PcInput_Call520220(i32 a, i32 b) {
  g_inputRemap->ClearInputsIfUsedInOtherVariations(a, b);
}

// FUNCTION: LEGOBATMAN 0x00522850
i32 PcInputForward5219d0(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g,
                         char *h) {
  return g_inputRemap->MakeCtrlStringEx(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522890
void InputRemapClass::SetDefaultGameInputs() {
  ClearGameInputs();
  AddGameInput(1, 0, -1, 0);
  AddGameInput(2, 0, -1, 0);
  AddGameInput(1, 1, -1, 0);
  AddGameInput(2, 1, -1, 0);
  AddGameInput(1, 2, -1, 0);
  AddGameInput(2, 2, -1, 0);
  AddGameInput(1, 3, -1, 0);
  AddGameInput(2, 3, -1, 0);
  AddGameInput(3, -1, 12, 0);
  AddGameInput(3, -1, 13, 0);
  AddGameInput(3, -1, 14, 0);
  AddGameInput(3, -1, 15, 0);
  AddGameInput(3, -1, 4, 0);
  AddGameInput(3, -1, 5, 0);
  AddGameInput(3, -1, 6, 0);
  AddGameInput(3, -1, 7, 0);
  AddGameInput(2, 4, 2, 0);
  AddGameInput(2, 5, 0, 0);
  AddGameInput(2, 6, 3, 0);
  AddGameInput(2, 7, 1, 0);
  AddGameInput(3, -1, 9, 0);
  AddGameInput(3, -1, 10, 0);
  AddGameInput(3, -1, 8, 0);
  AddGameInput(3, -1, 11, 0);
}

// FUNCTION: LEGOBATMAN 0x00522bc0
i32 InputRemapClass::DeviceIsKnown(i32 port, u8 mask) {
  return FindKnownCTRLMappingsVariation(mask, port, 0) != 0;
}

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_game);
extern iptr g_unk0094d3a8;
extern iptr g_unk0094d3ac;
#ifdef _MSC_VER
extern "C" int sprintf(char *, const char *, ...);
#else
#include <stdio.h>
#endif

u8 g_unk009cff50;

// FUNCTION: LEGOBATMAN 0x00522be0
void InputRemapClass::SaveKnownMappings(KNOWNJOYPADMAPPINGS *records, i32 count,
                                        char *directory) {
  if (!g_PCSettings.f408) {
    char path[1024];
    i32 i;
    NuStrCpy(path, directory);
    NuStrCat(path, "Mappings.dat");
    FILE *file = (FILE *)PcOpenPlatformFile(path, "", 0, "wb");
    if (file != 0) {
      i = 0x4d415056;
      fwrite(&i, 4, 1, file);
      i = 19;
      fwrite(&i, 4, 1, file);
      fwrite(records, count * sizeof(*records), 1, file);
      fclose(file);
    }
    for (i = 0; i < count; ++i) {
      if (records[i].name[0] && g_unk009cff50) {
        DebugSaveMappingAsText(directory, &records[i]);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522d00
void InputRemapClass::SaveGlobalKnownMappings() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  SaveKnownMappings((KNOWNJOYPADMAPPINGS *)this, 0x40, buf);
}

// FUNCTION: LEGOBATMAN 0x00522d70
void InputRemapClass::InitCTRLMappings(i32 mask, i32 port) {
  KNOWNJOYPADMAPPINGS *config =
      FindKnownCTRLMappingsVariation((u8)mask, port, preferred_key);
  if (!config) {
    config = FindKnownCTRLMappingsVariation((u8)mask, port, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, port, config->key, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005233f0
void CD3DInput::RescanDevices() {
  DEVICEPORT *devices = g_inputRemap->devices;
  InputRemapClass *runtime = g_inputRemap;
  device_count = 0;
  PcXInputDeviceCount = 0;
  for (i32 port = 0; port < 4; ++port) {
    XINPUT_CAPABILITIES caps;
    DEVICEPORT *record = &devices[port];
    if (XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &caps) == 0) {
      record->capabilities_valid = 1;
      runtime->GetUCComponentCounts(&caps, record);
      record->config_dirty = 1;
      ++device_count;
    } else {
      record->kind = 0;
      record->capabilities_valid = 0;
      record->device = NULL;
    }
  }
  for (i32 port = 4; port < 10; ++port) {
    DEVICEPORT *record = &devices[port];
    if (record->device != NULL) {
      record->device->Unacquire();
      if (record->device != NULL) {
        record->device->Release();
        record->device = NULL;
      }
    }
    record->kind = 0;
    record->capabilities_valid = 0;
  }
  if (nu_keyboard_owner.keyboard != NULL) {
    nu_keyboard_owner.keyboard->Unacquire();
    if (nu_keyboard_owner.keyboard != NULL) {
      nu_keyboard_owner.keyboard->Release();
      nu_keyboard_owner.keyboard = NULL;
    }
    for (i32 port = 10; port < 14; ++port) {
      devices[port].device = NULL;
      devices[port].kind = 0;
      devices[port].capabilities_valid = 0;
    }
  }
  IDirectInput8A *f = factory;
  device_count = 0;
  PcXInputDeviceCount = 0;
  f->EnumDevices(DI8DEVCLASS_KEYBOARD, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  f = factory;
  f->EnumDevices(DI8DEVCLASS_POINTER, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  f = factory;
  f->EnumDevices(DI8DEVCLASS_GAMECTRL, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
}

// FUNCTION: LEGOBATMAN 0x005206c0
i32 InputRemapClass::ReadJoyPad(i32 port, GENJOYSTATE *sample) {
  memset(sample->axes, 0, sizeof(sample->axes));
  memset(sample->buttons, 0, sizeof(sample->buttons));
  if (port < 0) {
    return 0;
  }
  if ((u32)(port - 10) <= 3) {
    if (nu_keyboard_owner.poll_status == 0) {
      return 0;
    }
    return (i8)devices[port].action_keys_active;
  }
  if (port < 4) {
    devices[port].back_pressed = 0;
    if (devices[port].kind != PC_INPUT_DEVICE_XINPUT) {
      return 0;
    }
    XINPUT_STATE state;
    if (XInputGetState(port, &state) != 0) {
      return 0;
    }
    if (!devices[port].capabilities_valid) {
      XINPUT_CAPABILITIES caps;
      devices[port].capabilities_valid =
          XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &caps) == 0;
      if (devices[port].capabilities_valid) {
        GetUCComponentCounts(&caps, &devices[port]);
      }
    }
    sample->buttons[7] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_START) != 0;
    sample->buttons[6] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_BACK) != 0;
    devices[port].back_pressed = sample->buttons[6];
    sample->buttons[128] =
        (u8)(state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP);
    sample->buttons[130] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
    sample->buttons[131] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
    sample->buttons[129] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;
    sample->buttons[3] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_Y) != 0;
    sample->buttons[1] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_B) != 0;
    sample->buttons[0] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_A) != 0;
    sample->buttons[2] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_X) != 0;
    sample->buttons[4] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
    sample->buttons[5] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
    sample->buttons[8] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0;
    sample->buttons[9] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
    sample->axes[0] = state.Gamepad.sThumbLX;
    if (state.Gamepad.sThumbLY == -32768) {
      state.Gamepad.sThumbLY = -32767;
    }
    sample->axes[1] = (i16)-state.Gamepad.sThumbLY;
    sample->axes[3] = state.Gamepad.sThumbRX;
    if (state.Gamepad.sThumbRY == -32768) {
      state.Gamepad.sThumbRY = -32767;
    }
    sample->axes[4] = (i16)-state.Gamepad.sThumbRY;
    sample->axes[6] = (i16)((u16)state.Gamepad.bLeftTrigger << 7);
    sample->axes[7] = (i16)((u16)state.Gamepad.bRightTrigger << 7);
    UCStretchToCorners(&sample->axes[0], &sample->axes[1]);
    UCStretchToCorners(&sample->axes[3], &sample->axes[4]);
  } else {
    IDirectInputDevice8A *device = devices[port].device;
    if (device == NULL) {
      return 0;
    }
    if (device->Poll() < 0) {
      device->Acquire();
      return 0;
    }
    DIJOYSTATE2 state;
    if (device->GetDeviceState(0x110, &state) != 0) {
      return 0;
    }
    sample->axes[0] = state.lX;
    sample->axes[1] = state.lY;
    sample->axes[2] = state.lZ;
    sample->axes[3] = state.lRx;
    sample->axes[4] = state.lRy;
    sample->axes[5] = state.lRz;
    sample->axes[6] = state.rglSlider[0];
    sample->axes[7] = state.rglSlider[1];
    sample->axes[8] = state.lVX;
    sample->axes[9] = state.lVY;
    sample->axes[10] = state.lVZ;
    sample->axes[11] = state.lVRx;
    sample->axes[12] = state.lVRy;
    sample->axes[13] = state.lVRz;
    sample->axes[14] = state.rglVSlider[0];
    sample->axes[15] = state.rglVSlider[1];
    sample->axes[16] = state.lAX;
    sample->axes[17] = state.lAY;
    sample->axes[18] = state.lAZ;
    sample->axes[19] = state.lARx;
    sample->axes[20] = state.lARy;
    sample->axes[21] = state.lARz;
    sample->axes[22] = state.rglASlider[0];
    sample->axes[23] = state.rglASlider[1];
    sample->axes[24] = state.lFX;
    sample->axes[25] = state.lFY;
    sample->axes[26] = state.lFZ;
    sample->axes[27] = state.lFRx;
    sample->axes[28] = state.lFRy;
    sample->axes[29] = state.lFRz;
    sample->axes[30] = state.rglFSlider[0];
    sample->axes[31] = state.rglFSlider[1];
    NuMemCpy(sample->buttons, state.rgbButtons, devices[port].button_count);
    if ((i32)state.rgdwPOV[0] >= 0) {
      i32 direction = (i32)state.rgdwPOV[0] / 4500;
      sample->buttons[128] = PcInputPovBits[direction] & 1;
      sample->buttons[129] = (PcInputPovBits[direction] & 2) != 0;
      sample->buttons[130] = (PcInputPovBits[direction] & 4) != 0;
      sample->buttons[131] = (PcInputPovBits[direction] & 8) != 0;
    } else {
      sample->buttons[131] = 0;
      sample->buttons[130] = 0;
      sample->buttons[129] = 0;
      sample->buttons[128] = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520f60
i32 InputRemapClass::RemapInputs(i32 port, CONTROLLERRESULTS *out, i32 valid,
                                 GENJOYSTATE *raw, GENMOUSESTATE *motion,
                                 u8 **keys) {
  u8 *key_state = *keys;
  u32 buttons = 0;
  i32 step;
  if (ramp_seconds == 0.0f) {
    step = 32768;
  } else {
    step = (i32)(NuTimeGetFrameTime() * (32768.0 / ramp_seconds));
    if (step == 0) {
      step = 1;
    }
  }
  i32 device = port;
  if (device >= 10 && device < 14 && keyboard_ui_override) {
    step = 32768;
  }
  i16 sums[8];
  memset(sums, 0, sizeof(sums));
  for (i32 n = 0; n < shutdown_state; ++n) {
    PC_INPUT_BINDING *binding = &devices[port].bindings[n];
    PC_INPUT_COMMAND *command = &commands[n];
    i16 *retained = (i16 *)&devices[port].reset_pairs[n].first;
    i32 index = binding->value;
    u8 digital = 1;
    u8 pressed = 0;
    if (index >= 0) {
      i32 value;
      switch (binding->kind) {
      case PC_BINDING_MOUSE_BUTTON:
        pressed = motion->buttons[index];
        break;
      case PC_BINDING_MOUSE_AXIS:
      case PC_BINDING_MOUSE_AXIS_REVERSED:
        if (valid) {
          if (PcMouseAxisModes[index] == 0) {
            value = (i32)motion->delta[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            pressed = value > 0;
            value *= 8;
            if (value > 32767) {
              value = 32767;
            }
            if (value < -32767) {
              value = -32767;
            }
          } else {
            if (PcMouseAxisModes[index] == 2) {
              if (motion->accumulated[index] > 256.0f) {
                motion->accumulated[index] = 256.0f;
              }
              if (motion->accumulated[index] < -256.0f) {
                motion->accumulated[index] = -256.0f;
              }
              i32 moved = (i32)motion->delta[index];
              if (abs(moved) < 5) {
                PcMouseAxisIdle[index] += NuTimeGetFrameTime();
              } else {
                PcMouseAxisIdle[index] = 0.0f;
              }
              if (PcMouseAxisIdle[index] > 0.5f) {
                f32 accumulated = motion->accumulated[index];
                if (accumulated != 0.0f) {
                  if (accumulated > 0.0f && accumulated < 128.0f) {
                    accumulated -= 1.0f;
                  } else if (accumulated < 0.0f && accumulated > -128.0f) {
                    accumulated += 1.0f;
                  } else {
                    accumulated = (f32)(accumulated - accumulated * 0.0078125);
                  }
                  motion->accumulated[index] = accumulated;
                }
              }
            }
            value = (i32)motion->accumulated[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            if (value >= 32) {
              value = ((value - 31) * 32512) / 96;
            } else if (value < -32) {
              value = ((value + 32) * 32512) / 96;
            } else {
              value = 0;
            }
            if (value > 32767) {
              value = 32767;
            }
            if (value < -32767) {
              value = -32767;
            }
          }
          if (command->active == 2 || command->active == 3) {
            *retained = (i16)(value > 0 ? value : 0);
          } else {
            *retained = (i16)(value < 0 ? value : 0);
          }
          digital = 0;
        }
        break;
      case PC_BINDING_KEY:
        if (!suppress_key_1 || index != 1) {
          pressed = key_state[index];
        }
        break;
      case PC_BINDING_JOYSTICK_BUTTON:
        if (valid) {
          pressed = raw->buttons[index];
        }
        break;
      case PC_BINDING_JOYSTICK_AXIS:
      case PC_BINDING_JOYSTICK_AXIS_REVERSED:
        if (valid) {
          value = raw->axes[index];
          if (binding->kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
            value = -value;
          }
          if (value > 32767) {
            value = 32767;
          }
          if (command->active == 2 || command->active == 3) {
            *retained = (i16)(value > 0 ? value : 0);
          } else {
            *retained = (i16)(value < 0 ? value : 0);
          }
          i32 magnitude = abs(*retained);
          pressed = magnitude > axis_threshold;
          digital = 0;
        }
        break;
      }
      i8 button = command->button;
      if (button >= 0) {
        if (pressed) {
          buttons |= 1u << button;
        } else if (!digital) {
          if (*retained > axis_threshold) {
            buttons |= 1u << button;
          }
          if (*retained < -axis_threshold) {
            buttons |= 1u << button;
          }
        }
      }
    }
    if (command->axis >= 0) {
      if (digital) {
        i32 value;
        if (pressed) {
          if (command->active == 2 || command->active == 3) {
            value = *retained + step;
            if (value > 32767) {
              value = 32767;
            }
          } else {
            value = *retained - step;
            if (value < -32768) {
              value = -32768;
            }
          }
        } else {
          value = *retained;
          if (value < 0) {
            value += step;
            if (value > 0) {
              value = 0;
            }
          } else {
            value -= step;
            if (value < 0) {
              value = 0;
            }
          }
        }
        *retained = (i16)value;
      }
      sums[command->axis] = (i16)((u16)sums[command->axis] + (u16)*retained);
    }
  }
  out->analog[0] = (u8)((sums[0] + 32768) >> 8);
  out->analog[1] = (u8)((sums[1] + 32768) >> 8);
  out->analog[2] = (u8)((sums[2] + 32768) >> 8);
  out->analog[3] = (u8)((sums[3] + 32768) >> 8);
  out->analog[4] = (u8)(sums[4] >> 7);
  out->analog[5] = (u8)(sums[5] >> 7);
  out->analog[6] = (u8)(sums[6] >> 7);
  out->analog[7] = (u8)(sums[7] >> 7);
  out->buttons = buttons;
  return 1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x005214b0
u32 InputRemapClass::KeySafeToMenuMap(i32 port, u32 buttons, i32 key,
                                      i32 mouse_button, i32 axis, i32 direction,
                                      u32 bit) {
  if (key >= 0 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + key]) {
    buttons |= bit;
  }
  if (mouse_button >= 0 && mouse.buttons[mouse_button]) {
    buttons |= bit;
  }
  if (axis >= 0) {
    if ((direction > 0 && mouse.delta[axis] > 0.0f) ||
        (direction < 0 && mouse.delta[axis] < 0.0f)) {
      buttons |= bit;
    }
  }
  return buttons;
}

// FUNCTION: LEGOBATMAN 0x0051f650
void InputRemapClass::MapMouseToAnalogue(CONTROLLERRESULTS *sample) {
  (void)NuTimeGetFrameTime();
  f32 goal = 0.0f;
  InputRemapClass *runtime = g_inputRemap;
  f32 x = (f32)(runtime->mouse.delta[0] * -4.0);
  f32 y = (f32)(runtime->mouse.delta[1] * -4.0);
  f32 square = x * x + y * y;
  if (square > 100000.0f) {
    PcMouseTargetAngle = NuAtan2D(x, y);
    i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    if (difference > 32768) {
      PcMouseCurrentAngle += 65536;
    } else if (difference < -32768) {
      PcMouseCurrentAngle -= 65536;
    }
  }
  f32 frame_time = NuTimeGetFrameTime();
  PcMouseInterpolation = 1.0f - 1.0f / NuPowCached(2.0f, frame_time * 4.0);
  i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  f32 movement = PcMouseInterpolation * (f32)difference;
  f32 angle = movement + (f32)PcMouseCurrentAngle;
  PcMouseCurrentAngle = (i32)angle;
  difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  if (difference > 32768) {
    difference -= 65536;
  } else if (difference < -32768) {
    difference += 65536;
  }
  if (abs(difference) > 100) {
    goal = 0.3f;
  }
  if (sample->analog[1] < 112) {
    goal = 0.7f;
  }
  if (sample->analog[1] > 144) {
    goal = 1.0f;
  }
  f32 radius_delta = goal - PcMouseRadius;
  radius_delta *= PcMouseInterpolation;
  PcMouseRadius += radius_delta;
  i32 cosine_angle = PcMouseCurrentAngle + 16384;
  i32 sine_angle = PcMouseCurrentAngle;
  f32 fx = -NuSinApprox(cosine_angle) * PcMouseRadius;
  fx += 1.0;
  f32 scaled_x;
  f32 *px = &scaled_x;
  *px = (f32)(fx * 127.5);
  f32 fy = -NuSinApprox(sine_angle) * PcMouseRadius;
  fy += 1.0;
  f32 scaled_y = (f32)(fy * 127.5);
  sample->analog[0] = (u8)(i32)scaled_y;
  sample->analog[1] = (u8)(i32)scaled_x;
}

// FUNCTION: LEGOBATMAN 0x00521670
void InputRemapClass::ScanPort(i32 port) {
  u32 mask = 1u << port;
  if (!(action_mask & mask) || (completed_mask & mask)) {
    return;
  }
  completed_mask |= mask;
  action_mask &= ~mask;
  if ((u32)(port - 10) <= 3) {
    if (capture_available) {
      captures[port] = captures[10];
      return;
    }
    capture_available = 1;
    port = 10;
    i32 groups = (nu_keyboard_owner.key_count + 3) / 4;
    for (i32 group = 0; group < groups; ++group) {
      if (((const u32 *)keyboard_state)[group] != 0) {
        i32 key = group * 4;
        for (i32 lane = 0; lane < 4; ++lane, ++key) {
          if (key >= nu_keyboard_owner.key_count) {
            break;
          }
          if (keyboard_state[key]) {
            captures[port].kind[0] = PC_BINDING_KEY;
            captures[port].value[0] = (i16)key;
            break;
          }
        }
        break;
      }
    }
    if (nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons &&
        nu_keyboard_owner.mouse_axes >= 2 &&
        nu_keyboard_owner.mouse_buttons >= 2) {
      for (i32 button = 0; button < 8; ++button) {
        if (mouse.buttons[button]) {
          captures[port].kind[1] = PC_BINDING_MOUSE_BUTTON;
          captures[port].value[1] = (i16)button;
          break;
        }
      }
      i32 x = (i32)mouse.accumulated[0];
      i32 y = (i32)mouse.accumulated[1];
      i32 z = (i32)mouse.accumulated[2];
      if (abs(x) > abs(y)) {
        if (abs(x) > motion_threshold) {
          if (x > 0) {
            captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
          } else {
            captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
          }
          captures[port].value[2] = 0;
        }
      } else if (abs(y) > motion_threshold) {
        if (y > 0) {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
        } else {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
        }
        captures[port].value[2] = 1;
      }
      if (z) {
        if (z > 0) {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
        } else {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
        }
        captures[port].value[2] = 2;
      }
    }
    return;
  }
  for (i32 axis = 0; axis < 32; ++axis) {
    if (raw_sample.axes[axis] > 16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS;
      captures[port].value[2] = (i16)axis;
      break;
    }
    if (raw_sample.axes[axis] < -16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS_REVERSED;
      captures[port].value[2] = (i16)axis;
      break;
    }
  }
  for (i32 button = 0; button < devices[port].button_count; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
  for (i32 button = 128; button <= 131; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
}

// The axis half of ExportConfig: one binding written as the config's axis
// entry.
static __forceinline void ExportAxisBinding(KNOWNJOYPADMAPPINGS *config,
                                            i32 axis, i32 active, i32 kind,
                                            const PC_INPUT_BINDING *binding) {
  if (kind == 12 || kind == 13) {
    config->all_axes[axis][0] = (u8)kind;
    u8 value = (u8)binding->value;
    config->all_axes[axis][1] = value;
    config->all_axes[axis][2] = value;
    return;
  }
  if (kind == PC_BINDING_JOYSTICK_AXIS ||
      kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
    config->all_axes[axis][1] = (u8)binding->value;
    config->all_axes[axis][2] = (u8)binding->value;
    if (active == 3) {
      config->all_axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
    } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) ||
               (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
      config->all_axes[axis][0] = 2;
    } else {
      config->all_axes[axis][0] = 3;
    }
    return;
  }
  if (kind == PC_BINDING_MOUSE_AXIS || kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
    config->all_axes[axis][1] = (u8)binding->value;
    config->all_axes[axis][2] = (u8)binding->value;
    if (active == 3) {
      config->all_axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
    } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) ||
               (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
      config->all_axes[axis][0] = 5;
    } else {
      config->all_axes[axis][0] = 6;
    }
    return;
  }
  if (kind == PC_BINDING_JOYSTICK_BUTTON) {
    config->all_axes[axis][0] = 11;
    if (active == 2 || active == 3) {
      config->all_axes[axis][2] = (u8)binding->value;
      return;
    }
    config->all_axes[axis][1] = (u8)binding->value;
    return;
  }
  if (kind == PC_BINDING_KEY) {
    config->all_axes[axis][0] = 10;
    if (active == 2 || active == 3) {
      config->all_axes[axis][2] = (u8)binding->value;
      return;
    }
    config->all_axes[axis][1] = (u8)binding->value;
  }
}

// FUNCTION: LEGOBATMAN 0x0051d280
void InputRemapClass::ReGenMappingStorage(i32 port, KNOWNJOYPADMAPPINGS *config,
                                          i32 auxiliary, i32 bank, i32 key) {
  PC_INPUT_BINDING *bindings =
      auxiliary ? auxiliary_bindings[bank] : devices[port].bindings;
  for (i32 i = 0; i < 8; ++i) {
    config->all_axes[i][0] = 0;
    config->all_axes[i][1] = 255;
    config->all_axes[i][2] = 255;
  }
  for (i32 i = 0; i < 16; ++i) {
    config->buttons[i][0] = 0;
    config->buttons[i][1] = 0;
  }
  for (i32 action = 0; action < shutdown_state; ++action) {
    i32 active = commands[action].active;
    i32 axis = commands[action].axis;
    i32 button = commands[action].button;
    i32 kind = bindings[action].kind;
    if (!kind) {
      continue;
    }
    if (axis >= 0) {
      ExportAxisBinding(config, axis, active, kind, &bindings[action]);
    }

    if (button >= 0 &&
        (kind == PC_BINDING_JOYSTICK_AXIS ||
         kind == PC_BINDING_JOYSTICK_AXIS_REVERSED ||
         kind == PC_BINDING_JOYSTICK_BUTTON || kind == PC_BINDING_KEY ||
         kind == 4 || kind == PC_BINDING_MOUSE_AXIS ||
         kind == PC_BINDING_MOUSE_AXIS_REVERSED || kind == 12 || kind == 13)) {
      config->buttons[button][0] = (u8)kind;
      config->buttons[button][1] = (u8)bindings[action].value;
    }
  }
  for (i32 i = 0; i < 8; ++i) {
    if (config->all_axes[i][1] == 255 || config->all_axes[i][2] == 255) {
      config->all_axes[i][0] = 0;
      config->all_axes[i][2] = 0;
      config->all_axes[i][1] = 0;
    }
  }
  memset(config->name, 0, sizeof(config->name));
  NuMemCpy(config->name, devices[port].name, NuStrLen(devices[port].name));
  config->product_id = devices[port].product.Data1;
  config->guid_data2 = devices[port].product.Data2;
  config->guid_data3 = devices[port].product.Data3;
  for (i32 i = 0; i < 8; ++i) {
    config->guid_data4[i] = devices[port].product.Data4[i];
  }
  config->button_count = devices[port].button_count;
  config->pov_count = devices[port].pov_count;
  config->axis_count = devices[port].axis_count;
  u16 deadzone = devices[port].deadzone;
  i16 saved_key = (i16)key;
  config->deadzone = deadzone;
  config->alternate_deadzone = devices[port].alternate_deadzone;
  config->key = saved_key;
}

// FUNCTION: LEGOBATMAN 0x0051d800
void InputRemapClass::InitCTRLMappingsVariationWithMapping(
    KNOWNJOYPADMAPPINGS *config, i32 port, i32 key, i32 auxiliary,
    i32 auxiliary_port) {
  PC_INPUT_BINDING *bindings;
  if (auxiliary) {
    auxiliary_ports[auxiliary_port] = port;
    bindings = auxiliary_bindings[auxiliary_port];
  } else {
    bindings = devices[port].bindings;
  }
  devices[port].config_present = config != NULL;
  devices[port].config_dirty = 0;
  for (i32 i = 0; i < 32; ++i) {
    bindings[i].kind = PC_BINDING_NONE;
    bindings[i].value = 0;
  }
  if (config != NULL) {
    devices[port].config_installed = 1;
    if (!auxiliary) {
      devices[port].deadzone = config->deadzone;
      devices[port].alternate_deadzone = config->alternate_deadzone;
    }
    PC_INPUT_BINDING *binding = bindings;
    for (i32 i = 0; i < 32; ++i, ++binding) {
      if (commands[i].active) {
        i32 axis = commands[i].axis;
        i32 button = commands[i].button;
        if (axis >= 0) {
          i32 kind = config->axes[axis][0];
          i32 primary = config->axes[axis][1];
          i32 secondary = config->axes[axis][2];
          switch (kind) {
          case 10:
            binding->kind = PC_BINDING_KEY;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case 11:
            binding->kind = PC_BINDING_JOYSTICK_BUTTON;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case 12:
          case 13:
            binding->kind = kind;
            binding->value = secondary;
            break;
          }
        }
        if ((u32)button <= 15 && binding->kind == PC_BINDING_NONE) {
          i32 kind = config->buttons[button][0];
          i32 value = config->buttons[button][1];
          switch (kind) {
          case PC_BINDING_JOYSTICK_BUTTON:
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
            binding->value = value;
            binding->kind = kind;
            break;
          case PC_BINDING_MOUSE_BUTTON:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case PC_BINDING_KEY:
            binding->value = value;
            binding->kind = kind;
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522dc0
void InputRemapClass::SetCtrlProfileDefaults() {
  KNOWNJOYPADMAPPINGS *config;
  NuStrCpy(devices[10].name, "KeyboardMouse1");
  devices[10].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE1;
  devices[10].product.Data1 = 1;
  devices[10].config_dirty = 1;
  devices[10].capabilities_valid = 1;
  devices[10].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 10,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 10, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 10, config->key, 0, 0);
  }
  devices[11].device = nu_keyboard_owner.keyboard;
  NuStrCpy(devices[11].name, "Keyboard1");
  devices[11].kind = PC_INPUT_DEVICE_KEYBOARD1;
  devices[11].product.Data1 = 3;
  devices[11].config_dirty = 1;
  devices[11].capabilities_valid = 1;
  devices[11].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 11,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 11, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 11, config->key, 0, 0);
  }
  NuStrCpy(devices[12].name, "KeyboardMouse2");
  devices[12].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE2;
  devices[12].product.Data1 = 2;
  devices[12].config_dirty = 1;
  devices[12].capabilities_valid = 1;
  devices[12].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 12,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 12, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 12, config->key, 0, 0);
  }
  devices[13].device = nu_keyboard_owner.keyboard;
  NuStrCpy(devices[13].name, "Keyboard2");
  devices[13].kind = PC_INPUT_DEVICE_KEYBOARD2;
  devices[13].product.Data1 = 4;
  devices[13].config_dirty = 1;
  devices[13].capabilities_valid = 1;
  devices[13].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 13,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 13, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 13, config->key, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051cda0
void InputRemapClass::DebugGenMappingText(char *destination,
                                          KNOWNJOYPADMAPPINGS *config) {
  char text[256];
  char part[256];
  char character[2];
  sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id,
          config->guid_data2, config->guid_data3);
  for (i32 i = 0; i < 8; ++i) {
    i32 c = config->guid_data4[i];
    if (c < 32) {
      sprintf(part, "%d", c);
      strcat(text, part);
    } else {
      character[0] = (char)c;
      character[1] = 0;
      sprintf(part, "'%s'", character);
      strcat(text, part);
    }
    if (i < 7) {
      strcat(text, ",");
    } else {
      strcat(text, "}, //Guid stuff\n");
    }
  }
  NuStrCpy(destination, text);
  sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n",
          config->button_count, config->pov_count, config->axis_count,
          config->deadzone, config->alternate_deadzone, config->key);
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]],
            config->axes[i][1], config->axes[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue thumb sticks\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ",
            PcInputBindingKindNames[config->axis_bindings[i][0]],
            config->axis_bindings[i][1], config->axis_bindings[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue shoulder buttons\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//l2,r2,l1,r1\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 4; i < 8; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//rup,rright,rdown,rleft\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 8; i < 12; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//select,l3,r3,start\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 12; i < 16; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//lup,lright,ldown,lleft\n");
  NuStrCat(destination, text);
}

// GLOBAL: LEGOBATMAN 0x0094aa9c
static i32 PcInputSelectedPort = -1;
// GLOBAL: LEGOBATMAN 0x009d02d0
DIDEVCAPS PcKeyboardCapabilities;
// GLOBAL: LEGOBATMAN 0x00909eb4
extern "C" const DIDATAFORMAT c_dfDIJoystick2;
// GLOBAL: LEGOBATMAN 0x00909cac
extern "C" const DIDATAFORMAT c_dfDIKeyboard;
// GLOBAL: LEGOBATMAN 0x008a6f64
extern "C" const GUID GUID_SysKeyboard;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x00522fb0
i32 InputRemapClass::MakeCtrlString(i32 device, i32 button, char *destination,
                                    i32 custom, i32 custom_index) {
  return MakeCtrlStringEx(device, button, destination, custom, custom_index, 1,
                          1, "()");
}

// FUNCTION: LEGOBATMAN 0x00522fe0
BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *) {
  InputRemapClass *state = g_inputRemap;
  DEVICEPORT *devices = state->devices;
  IDirectInputDevice8A *device;
  if (IsXInputProduct(&instance->guidProduct)) {
    PcInputSelectedPort = PcXInputDeviceCount;
    i32 port = PcInputSelectedPort;
    devices[port].product = instance->guidProduct;
    i32 length = (i32)strlen(instance->tszProductName);
    if (length > 63) {
      length = 63;
    }
    memset(devices[port].name, 0, 63);
    NuMemCpy(devices[port].name, instance->tszProductName, length);
    devices[port].kind = PC_INPUT_DEVICE_XINPUT;
    devices[port].capabilities_valid = 0;
    devices[port].deadzone = 64;
    XINPUT_CAPABILITIES capabilities;
    if (XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &capabilities) == 0) {
      state->GetUCComponentCounts(&capabilities, &devices[port]);
      if (devices[port].button_count == 10 && devices[port].axis_count == 5 &&
          devices[port].pov_count == 1) {
        devices[port].product.Data1 = 0x028e045e;
      }
    }
    KNOWNJOYPADMAPPINGS *config =
        state->FindKnownCTRLMappingsVariation(7, port, state->preferred_key);
    if (!config) {
      config = state->FindKnownCTRLMappingsVariation(7, port, -1);
    }
    if (config) {
      state->InitCTRLMappingsVariationWithMapping(config, port, config->key, 0,
                                                  0);
    }
    ++PcXInputDeviceCount;
    return 1;
  }
  u32 type = (u8)instance->dwDevType;
  IDirectInput8A *factory = nu_keyboard_owner.factory;
  if (type != DI8DEVTYPE_KEYBOARD) {
    if (type < DI8DEVTYPE_JOYSTICK || type > DI8DEVTYPE_GAMEPAD) {
      return 1;
    }
    if (factory->CreateDevice(instance->guidInstance, &device, NULL) < 0) {
      return 1;
    }
    i32 port;
    for (port = 4; port < 10; ++port) {
      if (devices[port].kind == PC_INPUT_DEVICE_NONE) {
        if (PcInputSelectedPort == -1) {
          PcInputSelectedPort = port;
        }
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        devices[port].capabilities_valid = device->GetCapabilities(&caps) == 0;
        devices[port].button_count = (i8)caps.dwButtons;
        devices[port].pov_count = (u8)caps.dwPOVs;
        devices[port].axis_count = (u8)caps.dwAxes;
        devices[port].device = device;
        devices[port].deadzone = 32;
        devices[port].kind = PC_INPUT_DEVICE_DIRECTINPUT;
        devices[port].config_dirty = 1;
        devices[port].product = instance->guidProduct;
        i32 length = (i32)strlen(instance->tszProductName);
        if (length > 63) {
          length = 63;
        }
        memset(devices[port].name, 0, 63);
        NuMemCpy(devices[port].name, instance->tszProductName, length);
        if (NuStrIStr((char *)instance->tszProductName, "Saitek") != NULL &&
            (NuStrIStr((char *)instance->tszProductName, "P2600") != NULL ||
             NuStrIStr((char *)instance->tszProductName, "P2900") != NULL)) {
          devices[port].button_count -= 2;
        }
        device->SetDataFormat(&c_dfDIJoystick2);
        device->SetCooperativeLevel(g_hwnd_0ad31c4,
                                    DISCL_EXCLUSIVE | DISCL_BACKGROUND);
        device->Acquire();
        ConfigureJoystickRanges(device);
        state->InitCTRLMappings(7, port);
        ++nu_keyboard_owner.device_count;
        break;
      }
    }
    return 1;
  }
  if (factory->CreateDevice(GUID_SysKeyboard, &nu_keyboard_owner.keyboard,
                            NULL) != 0) {
    return 1;
  }
  PcKeyboardCapabilities.dwSize = sizeof(PcKeyboardCapabilities);
  nu_keyboard_owner.keyboard->SetCooperativeLevel(
      g_hwnd_0ad31c4, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY);
  nu_keyboard_owner.keyboard->SetDataFormat(&c_dfDIKeyboard);
  nu_keyboard_owner.keyboard->Acquire();
  nu_keyboard_owner.keyboard->GetCapabilities(&PcKeyboardCapabilities);
  state->SetCtrlProfileDefaults();
  devices[10].device = nu_keyboard_owner.keyboard;
  devices[10].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[12].device = nu_keyboard_owner.keyboard;
  devices[12].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[11].device = nu_keyboard_owner.keyboard;
  devices[11].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[13].device = nu_keyboard_owner.keyboard;
  devices[13].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  nu_keyboard_owner.key_count = 256;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520220
i32 InputRemapClass::ClearInputsIfUsedInOtherVariations(i32 auxiliary_index,
                                                        i32 bank_count) {
  i32 missing = 0;
  if (!PcInput_PortIsKeyboard(auxiliary_ports[auxiliary_index])) {
    return 0;
  }
  PC_INPUT_BINDING *bindings = auxiliary_bindings[auxiliary_index];
  for (i32 bank = 0; bank < bank_count; ++bank) {
    if (bank == auxiliary_index ||
        !PcInput_PortIsKeyboard(auxiliary_ports[bank])) {
      continue;
    }
    PC_INPUT_BINDING *peer_bindings = auxiliary_bindings[bank];
    if (PcInputActionOrder[0] >= 0) {
      i8 *first_order = PcInputActionOrder;
      i32 first;
      while ((first = *first_order++) >= 0) {
        if (!bindings[first].kind) {
          continue;
        }
        i8 *second_order = PcInputActionOrder;
        i32 second;
        while ((second = *second_order++) >= 0) {
          if (bindings[second].kind && bindings[second].value != 255 &&
              bindings[first].value == peer_bindings[second].value &&
              bindings[first].kind == peer_bindings[second].kind) {
            bindings[first].value = 0;
            bindings[first].kind = PC_BINDING_NONE;
          }
        }
      }
    } else {
      for (i32 first = 0; first < 32; ++first) {
        if (!bindings[first].kind) {
          continue;
        }
        for (i32 second = 0; second < 32; ++second) {
          if (bindings[second].kind &&
              bindings[first].value == peer_bindings[second].value &&
              bindings[first].kind == peer_bindings[second].kind) {
            bindings[first].value = 0;
            bindings[first].kind = PC_BINDING_NONE;
          }
        }
      }
    }
  }
  i8 *order = PcInputActionOrder;
  i32 command;
  while ((command = *order++) >= 0) {
    i32 allowed = 1;
    if (PcInputCommandFilter != NULL) {
      allowed = PcInputCommandFilter(auxiliary_ports[auxiliary_index], command);
    }
    if (allowed && bindings[command].kind == PC_BINDING_NONE) {
      missing = 1;
      break;
    }
  }
  return missing;
}

// FUNCTION: LEGOBATMAN 0x00523550
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputSavePlayerConfig(i32 player) {
  InputRemapClass *state = g_inputRemap;
  KNOWNJOYPADMAPPINGS config;
  i32 port = NuPadGetPort(player);
  state->ReGenMappingStorage(port, &config, 0, 0, 0);
  state->UpdateMappingInList((KNOWNJOYPADMAPPINGS *)state, 64,
                             (KNOWNJOYPADMAPPINGS *)&config);
  state->SaveGlobalKnownMappings();
}
// From here: PCSettingsManager (Mac symbols); between pcbatman.cpp and
// pcapi.cpp by link order, file name unproven.

struct PadAutoCfgDevice {
  char pad0[0x4e34];
};

// FUNCTION: LEGOBATMAN 0x00523b60
void InputRemapClass::AutoPickControllers(i32 count) {
  i32 device = 0;
  for (i32 pad = 0; pad < count; ++pad) {
    i32 linked = NuPadGetPort(pad);
    for (; device < 14; ++device) {
      if (devices[device].kind != 0 &&
          (device < 10 || device > 13 || devices[device].action_keys_active)) {
        if (device != linked) {
          NuPadMapPlayerToPort(pad, device);
          NuPadSetConnected(device, 1);
          KNOWNJOYPADMAPPINGS *config =
              FindKnownCTRLMappingsVariation(7, device, preferred_key);
          if (!config) {
            config = FindKnownCTRLMappingsVariation(7, device, -1);
          }
          if (config) {
            InitCTRLMappingsVariationWithMapping(config, device, config->key, 0,
                                                 0);
          }
        }
        ++device;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005240c0
extern "C" void NuPadAutoConfigure(i32 count) {
  g_inputRemap->AutoPickControllers(count);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005240e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

// 0x006dd150; the legacy keys point straight at it. Name by Mac order
// (NuFParGetInt, NuFParGetOptionalInt, NuFParGetIntRDP).
i32 NuFParGetIntRDP(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x009d0300
char g_pcInputName[128];
// FUNCTION: LEGOBATMAN 0x00523740
void PcInputSaveConfiguration(void) { g_inputRemap->SaveGlobalKnownMappings(); }
// GLOBAL: LEGOBATMAN 0x009cff54
extern void (*g_unk009cff54)(void *);

#define SET_TEXT_INPUT_TABLES(names, labels)                                   \
  g_unk009cfae8 = (TextLabels005219d0 *)names;                                 \
  g_unk009cfb1c = (TextLabels005219d0 *)names;                                 \
  g_unk0094aa98 = (char **)labels;                                             \
  break

// FUNCTION: LEGOBATMAN 0x00523750
InputRemapClass::InputRemapClass() {
  memset(devices, 0, sizeof(devices));
  memset(primary, 0, sizeof(primary));
  memset(secondary, 0, sizeof(secondary));
  memset(&mouse, 0, 0x48);
  keyboard_state = NULL;
  memset(&raw_sample, 0, sizeof(raw_sample));
  {
    i32 n = 0;
    do {
      ((u8 *)auxiliary_bindings)[n] = 0;
    } while (++n < 512);
  }
  for (i32 i = 0; i < 32; ++i) {
    commands[i].active = 0;
    commands[i].button = -1;
    commands[i].axis = -1;
    commands[i].value = 0;
  }
  shutdown_state = 0;
  LoadGlobalKnownMappings();
  pending_binding = -1;
  first_mouse = 1;
  action_mask = 0;
  completed_mask = 0;
  for (i32 j = 0; j < 14; ++j) {
    mouse.port_activity[j] = 0;
    captures[j].kind[2] = 0;
    captures[j].kind[0] = 0;
    captures[j].kind[1] = 0;
    staged_capture[j].kind[2] = 0;
    staged_capture[j].kind[0] = 0;
    staged_capture[j].kind[1] = 0;
  }
  captured_port = -1;
  keyboard_ui_override = 0;
  preferred_key = 0;
  mouse.custom_bindings_active = 0;
  suppress_key_1 = 0;
  blocked_keys[0] = '\xff';
  for (i32 k = 0; k < 14; ++k) {
    for (i32 m = 0; m < 32; ++m) {
      devices[k].reset_pairs[m].first = 0;
      devices[k].reset_pairs[m].second = 0;
    }
  }
  ramp_seconds = 0.1f;
  axis_threshold = 0x1fff;
  motion_threshold = 32;
  read_mask = 0;
  keyboard_polled = 0;
  mouse_polled = 0;
  mouse_ui_override = 0;
  SetDefaultGameInputs();
  if (g_unk009cff54) {
    g_unk009cff54(this);
  }
  SetCtrlProfileDefaults();
  switch (NuLanguageGet()) {
  case 2:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00946ca0);
  case 0:
    SET_TEXT_INPUT_TABLES(g_unk00946060, g_unk00947410);
  case 5:
    SET_TEXT_INPUT_TABLES(g_unk009465a0, g_unk00947b80);
  case 7:
    SET_TEXT_INPUT_TABLES(g_unk00946680, g_unk00947ef8);
  case 4:
    SET_TEXT_INPUT_TABLES(g_unk00946760, g_unk00948270);
  case 6:
    SET_TEXT_INPUT_TABLES(g_unk00946840, g_unk009485e8);
  case 10:
    SET_TEXT_INPUT_TABLES(g_unk00946920, g_unk00948960);
  case 17:
    SET_TEXT_INPUT_TABLES(g_unk00946ae0, g_unk00949448);
  case 16:
    SET_TEXT_INPUT_TABLES(g_unk00946a00, g_unk00949090);
  case 15:
    SET_TEXT_INPUT_TABLES(g_unk00946bc0, g_unk009477c8);
  case 8:
    SET_TEXT_INPUT_TABLES(g_unk00946140, g_unk00948cd8);
  case 9:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949bb8);
  case 18:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949800);
  case 11:
    SET_TEXT_INPUT_TABLES(g_unk00946220, g_unk00949f70);
  case 12:
    SET_TEXT_INPUT_TABLES(g_unk00946300, g_unk0094a328);
  case 13:
    SET_TEXT_INPUT_TABLES(g_unk009463e0, g_unk0094a6e0);
  default:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00947058);
  }
}

#undef SET_TEXT_INPUT_TABLES

// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d02a9
extern signed char g_pcInputUnk009d02a9;
// GLOBAL: LEGOBATMAN 0x0094aa9c
extern i32 PcInputSelectedPort;
// GLOBAL: LEGOBATMAN 0x008a70d4
extern "C" const GUID IID_IDirectInput8A;
// GLOBAL: LEGOBATMAN 0x008a6f74
extern "C" const GUID GUID_SysMouse;
// GLOBAL: LEGOBATMAN 0x0090a0bc
extern "C" const DIDATAFORMAT c_dfDIMouse2;

BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *);
f32 NuTimeGetFrameTime(void);

static inline i32 PcInput_OutputEnabled() {
  return !(nu_keyboard_device_flags & 4) && g_unk0094d3a0;
}

static inline i32 PcInput_IsKeyboardPort(i32 port) {
  return port >= 10 && port < 14;
}

// __restrict: the original tests nu_keyboard_device_flags before the *buttons
// store, so it knew the store cannot reach that global.
// FUNCTION: LEGOBATMAN 0x00523c30
i32 InputRemapClass::NuPadReadPS(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                 u8 *l1, u8 *l2, u8 *r1, u8 *r2,
                                 u32 *__restrict buttons, u8 *unknown,
                                 i32 *flags) {
  InputRemapClass *runtime = this;
  i32 valid = 0;
  if (PcInput_IsKeyboardPort(port) &&
      !runtime->devices[port].action_keys_active) {
    return 0;
  }
  if (!runtime->keyboard_polled) {
    if (nu_keyboard_owner.rescan_count > 0) {
      nu_keyboard_owner.rescan_timer =
          (f32)((f64)nu_keyboard_owner.rescan_timer - NuTimeGetFrameTime());
      if (nu_keyboard_owner.rescan_timer <= 0.0f) {
        nu_keyboard_owner.rescan_timer += nu_keyboard_owner.rescan_interval;
        --nu_keyboard_owner.rescan_count;
        nu_keyboard_owner.RescanDevices();
      }
    }
    if (!runtime->keyboard_polled) {
      runtime->keyboard_polled = 1;
      runtime->keyboard_state = nu_keyboard_owner.ReadKey();
    }
  }
  runtime->ReadMouse();
  CONTROLLERRESULTS *sample = &runtime->devices[port].sample;
  if (!(runtime->read_mask & (1u << port))) {
    runtime->read_mask |= 1u << port;
    valid = runtime->ReadJoyPad(port, &runtime->raw_sample);
    if ((runtime->action_mask & (1u << port)) && valid) {
      runtime->ScanPort(port);
    }
    runtime->RemapInputs(port, sample, valid, &runtime->raw_sample,
                         &runtime->mouse, &runtime->keyboard_state);
    if ((port == 10 || port == 12) && !runtime->keyboard_ui_override) {
      runtime->MapMouseToAnalogue(sample);
    }
    if (runtime->keyboard_ui_override && valid) {
      if (PcInput_IsKeyboardPort(port)) {
        sample->buttons = 0;
      }
      int player = g_pcInputUnk009d02a9;
      i32 linked = NuPadGetPort(player);
      if (port == linked || (linked == -1 && PcInput_IsKeyboardPort(port))) {
        sample->buttons = runtime->GetMenuKeys(port, sample->buttons);
      }
    }
  }
  *buttons = sample->buttons;
  if (PcInput_OutputEnabled()) {
    *lx = sample->analog[0];
    *ly = sample->analog[1];
    *rx = sample->analog[2];
    *ry = sample->analog[3];
    *l1 = sample->analog[4];
    *l2 = sample->analog[5];
    *r1 = sample->analog[6];
    *r2 = sample->analog[7];
  } else {
    *lx = 0x80;
    *ly = 0x80;
    *rx = 0x80;
    *ry = 0x80;
    *l1 = 0x80;
    *l2 = 0x80;
    *r1 = 0x80;
    *r2 = 0x80;
    *buttons = 0;
  }
  *unknown = 0;
  *flags = 0;
  return valid;
}

// FUNCTION: LEGOBATMAN 0x00523ea0
void CD3DInput::Initialize(HWND window, HINSTANCE instance) {
  DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8A,
                     (void **)&factory, NULL);
  factory->CreateDevice(GUID_SysMouse, &mouse, NULL);
  {
    DIDEVCAPS capabilities;
    capabilities.dwSize = sizeof(capabilities);
    mouse->GetCapabilities(&capabilities);
    if (capabilities.dwFlags & DIDC_ATTACHED) {
      mouse_axes = capabilities.dwAxes;
      mouse_buttons = capabilities.dwButtons;
      mouse->SetCooperativeLevel(window, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
      mouse->SetDataFormat(&c_dfDIMouse2);
      DIPROPDWORD property;
      property.diph.dwHeaderSize = sizeof(property.diph);
      property.diph.dwSize = sizeof(property);
      property.diph.dwHow = DIPH_DEVICE;
      property.diph.dwObj = 0;
      property.dwData = DIPROPAXISMODE_ABS;
      mouse->SetProperty(DIPROP_AXISMODE, &property.diph);
      property.diph.dwSize = sizeof(property);
      property.diph.dwHeaderSize = sizeof(property.diph);
      property.diph.dwObj = 0;
      property.diph.dwHow = DIPH_DEVICE;
      property.dwData = 16;
      mouse->SetProperty(DIPROP_BUFFERSIZE, &property.diph);
      mouse->Acquire();
    } else {
      mouse_axes = 0;
      mouse_buttons = 0;
    }
  }
  g_inputRemap = new InputRemapClass;
  PcInput_EnableKeyboards(NULL, 0);
  IDirectInput8A *f = factory;
  PcXInputDeviceCount = 0;
  device_count = 0;
  f->EnumDevices(DI8DEVCLASS_KEYBOARD, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  factory->EnumDevices(DI8DEVCLASS_POINTER, DIEnumDevicesCallback, NULL,
                       DIEDFL_ATTACHEDONLY);
  factory->EnumDevices(DI8DEVCLASS_GAMECTRL, DIEnumDevicesCallback, NULL,
                       DIEDFL_ATTACHEDONLY);
  nu_keyboard_owner.rescan_interval = 0.2f;
  nu_keyboard_owner.rescan_timer = 0.2f;
  PcInputSelectedPort = -1;
  nu_keyboard_owner.rescan_count = 3;
}

// FUNCTION: LEGOBATMAN 0x00524070
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons,
                                u8 *unknown, i32 *flags) {
  if (g_inputRemap != 0) {
    return g_inputRemap->NuPadReadPS(port, lx, ly, rx, ry, l1, l2, r1, r2,
                                     buttons, unknown, flags);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005235c0
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
  g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
  return g_pcInputName;
}

// FUNCTION: LEGOBATMAN 0x00523600
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
  InputRemapClass *remap = g_inputRemap;
  if (pad < 0)
    pad = 0;
  pad = NuPadGetPort(pad);
  if (ctrl >= 0)
    return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
  *out = 0;
  return 0;
}

struct PcLoadDevice {
  i32 kind;
  u8 unknown_004[0x178];
};

// FUNCTION: LEGOBATMAN 0x00523650
extern "C" void PcInputLoadPlayerConfigs(i32 player) {
  InputRemapClass *runtime = g_inputRemap;
  KNOWNJOYPADMAPPINGS config;
  for (i32 port = 0; port < 14; ++port) {
    i32 owner = NuPadGetPlayer(port);
    if (runtime->devices[port].kind != 0 && (owner == -1 || owner == player)) {
      KNOWNJOYPADMAPPINGS *found =
          runtime->FindKnownCTRLMappingsVariation(3, port, player);
      if (found == NULL) {
        found = runtime->FindKnownCTRLMappingsVariation(3, port, -1);
        if (found == NULL) {
          continue;
        }
        runtime->InitCTRLMappingsVariationWithMapping(found, port, player, 1,
                                                      player);
        runtime->ReGenMappingStorage(port, &config, 1, player, player);
        runtime->UpdateMappingInList((KNOWNJOYPADMAPPINGS *)runtime->primary,
                                     64, &config);
        runtime->SaveGlobalKnownMappings();
        runtime->InitCTRLMappingsVariationWithMapping(&config, port, player, 0,
                                                      -1);
      }
      NuPadMapPlayerToPort(player, port);
      NuPadSetConnected(port, 1);
      return;
    }
  }
}

struct Unk_00524100_s {
  u8 unk_00[0x47b];
  u8 value; // 0x47b
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00524100
u8 Unk_00524100_s::Get() { return value; }

struct Unk_00524110_s {
  u8 unk_00[0x608];
  i32 value; // 0x608
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00524110
i32 *Unk_00524110_s::Get() { return &value; }

struct Unk_00524120_s {
  u8 unk_00[0x470];
  u8 value; // 0x470
  u8 Get(i32 mode);
};

// FUNCTION: LEGOBATMAN 0x00524120
u8 Unk_00524120_s::Get(i32 mode) {
  u8 result = 1;
  if (mode == 2)
    result = value;
  return result;
}

// FUNCTION: LEGOBATMAN 0x005246d0
void PCSettingsManager::SetWidescreen(i32 v) {
  widescreen = v;
  i32 t = g_PCSettings.widescreen;
  if (t == 3)
    t = d3dCore.nominal_aspect2;
  nuapi.video_aspect = t;
}

// FUNCTION: LEGOBATMAN 0x00524700
void PCSettingsManager::SetBloomSupported(bool v) {
  bloom_supported = v;
  if (!v)
    f458 = v;
}

// FUNCTION: LEGOBATMAN 0x00524720
void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
  g_PCSettings.file_version = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524740
void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
  g_PCSettings.screen_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524760
void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
  g_PCSettings.screen_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524780
void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
  g_PCSettings.window_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247a0
void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
  g_PCSettings.window_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247c0
void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
  g_PCSettings.window_left = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247e0
void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
  g_PCSettings.window_top = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524800
void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
  g_PCSettings.screen_refresh_rate = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524820
void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
  g_PCSettings.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524840
void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
  g_PCSettings.fsaa = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524860
void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
  g_PCSettings.widescreen = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524880
void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
  g_PCSettings.texture_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005248a0
void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
  g_PCSettings.force_multithreaded_d3d = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248c0
void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
  g_PCSettings.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248e0
void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
  g_PCSettings.sfx_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524900
void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
  g_PCSettings.music_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524920
void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
  g_PCSettings.master_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524940
void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
  g_PCSettings.music_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524960
void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
  g_PCSettings.mouse_sensitivity = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524980
void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
  g_PCSettings.invert_y = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249a0
void PCSettingsManager::xReadVibration(NUFPAR *parser) {
  g_PCSettings.vibration = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249c0
void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
  g_PCSettings.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249e0
void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
  g_PCSettings.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a00
void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
  g_PCSettings.desired_shadow_method = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a20
void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
  g_PCSettings.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a40
void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
  g_PCSettings.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a60
void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
  g_PCSettings.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a80
void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
  g_PCSettings.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524aa0
void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
  g_PCSettings.edge_aa_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ac0
void PCSettingsManager::xReadSSAOEnabled(NUFPAR *parser) {
  g_PCSettings.ssao_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ae0
void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
  g_PCSettings.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b00
void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
  g_PCSettings.use_hires = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b20
void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
  g_PCSettings.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b40
void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
  g_PCSettings.force_shader_model = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524b60
i32 Unk_00524b60(NUFPAR *parser) { return NuFParGetIntRDP(parser); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_pcsettingsmanager_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

// FUNCTION: LEGOBATMAN 0x00524b70
void PCSettingsManager::ValidateSettings() {
  if (screen_width <= 0)
    screen_width = d3dCore.desktop_mode.Width;
  if (screen_height <= 0)
    screen_height = d3dCore.desktop_mode.Height;
  if (window_width <= 0)
    window_width = screen_width;
  if (window_height <= 0)
    window_height = screen_height;
  if (screen_refresh_rate < 0)
    screen_refresh_rate = d3dCore.desktop_mode.RefreshRate;
  if (fsaa < 0 || fsaa >= 5)
    fsaa = 0;
  if (widescreen < 0 || widescreen > 3)
    widescreen = 3;
  if (texture_quality < 0 || texture_quality >= 2)
    texture_quality = 1;
  if (sfx_volume < 0 || sfx_volume > 10)
    sfx_volume = 10;
  if (music_volume < 0 || music_volume > 10)
    music_volume = 10;
  if (master_volume < 0 || master_volume > 10)
    master_volume = 10;
  if (shadow_method < 0 || shadow_method >= 3)
    shadow_method = 2;
  if (desired_shadow_method < 0 || desired_shadow_method >= 3)
    desired_shadow_method = 2;
  if (dynamic_light_quality < 0 || dynamic_light_quality >= 3)
    dynamic_light_quality = 2;
  if (desired_dynamic_light_quality < 0 || desired_dynamic_light_quality >= 3)
    desired_dynamic_light_quality = 2;
  if (force_shader_model < 0 || force_shader_model > 3)
    force_shader_model = 0;
}

// FUNCTION: LEGOBATMAN 0x00524ce0
void FUN_00524ce0(void) { g_PCSettings.Save(); }

// FUNCTION: LEGOBATMAN 0x00524cf0
extern "C" i32 PCSettingsUseHires(void) { return g_PCSettings.use_hires != 0; }

#include <string.h>

void PcCreateUserFolder(char *path);

// FUNCTION: LEGOBATMAN 0x00524d00
PCSettingsManager::PCSettingsManager() {
  file_version = -1;
  f43c = 1;
  f408 = 0;
  edge_aa_supported = 0;
  ssao_supported = 0;
  vendor_extensions_supported = 0;
  f488 = 0;
  f48c = 0;
  f490 = 0;
  bloom_supported = 1;
  f458 = 1;
  dof_supported = 1;
  f470 = 1;
  speed_blur_supported = 1;
  process_colour_supported = 1;
  f47d = 1;
  f484 = 0x5a;
  ApplyDefaults();
}

PCSettingsManager g_PCSettings;

// FUNCTION: LEGOBATMAN 0x00524d80
void PCSettingsManager::Initialise(char *a, bool b, bool c) {
  f408 = c;
  if (!c) {
    PcCreateUserFolder(path);
    strcat(path, "pcconfig.txt");
  }
  registry_key = a;
  f47e = b;
  ApplyDefaults();
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"

// GLOBAL: LEGOBATMAN 0x0094ba60
nufpcomjmp_s g_pcConfigKeywords[38] = {
    {"FileVersion", (void (*)(NUFPAR *))PCSettingsManager::xReadFileVersion},
    {"ScreenWidth", (void (*)(NUFPAR *))PCSettingsManager::xReadScreenWidth},
    {"ScreenHeight", (void (*)(NUFPAR *))PCSettingsManager::xReadScreenHeight},
    {"WindowWidth", (void (*)(NUFPAR *))PCSettingsManager::xReadWindowWidth},
    {"WindowHeight", (void (*)(NUFPAR *))PCSettingsManager::xReadWindowHeight},
    {"WindowLeft", (void (*)(NUFPAR *))PCSettingsManager::xReadWindowLeft},
    {"WindowTop", (void (*)(NUFPAR *))PCSettingsManager::xReadWindowTop},
    {"ScreenRefreshRate",
     (void (*)(NUFPAR *))PCSettingsManager::xReadScreenRefreshRate},
    {"VerticalSync", (void (*)(NUFPAR *))PCSettingsManager::xReadVerticalSync},
    {"FSAA", (void (*)(NUFPAR *))PCSettingsManager::xReadFSAA},
    {"Widescreen", (void (*)(NUFPAR *))PCSettingsManager::xReadWidescreen},
    {"TextureQuality",
     (void (*)(NUFPAR *))PCSettingsManager::xReadTextureQuality},
    {"ForceMultithreadedD3D",
     (void (*)(NUFPAR *))PCSettingsManager::xReadForceMultithreadedD3D},
    {"IgnoreVendorPresets",
     (void (*)(NUFPAR *))PCSettingsManager::xReadIgnoreVendorPresets},
    {"SFXVolume", (void (*)(NUFPAR *))PCSettingsManager::xReadSFXVolume},
    {"MusicVolume", (void (*)(NUFPAR *))PCSettingsManager::xReadMusicVolume},
    {"MasterVolume", (void (*)(NUFPAR *))PCSettingsManager::xReadMasterVolume},
    {"MusicEnabled", (void (*)(NUFPAR *))PCSettingsManager::xReadMusicEnabled},
    {"MouseSensitivity",
     (void (*)(NUFPAR *))PCSettingsManager::xReadMouseSensitivity},
    {"InvertY", (void (*)(NUFPAR *))PCSettingsManager::xReadInvertY},
    {"Vibration", (void (*)(NUFPAR *))PCSettingsManager::xReadVibration},
    {"BloomEnabled", (void (*)(NUFPAR *))PCSettingsManager::xReadBloomEnabled},
    {"DofEnabled", (void (*)(NUFPAR *))PCSettingsManager::xReadDofEnabled},
    {"DesiredShadowMethod",
     (void (*)(NUFPAR *))PCSettingsManager::xReadDesiredShadowMethod},
    {"ShadowsEnabled",
     (void (*)(NUFPAR *))PCSettingsManager::xReadShadowsEnabled},
    {"DesiredDynamicLightQuality",
     (void (*)(NUFPAR *))PCSettingsManager::xReadDesiredDynamicLightQuality},
    {"SpeedBlurEnabled",
     (void (*)(NUFPAR *))PCSettingsManager::xReadSpeedBlurEnabled},
    {"ProcessColourEnabled",
     (void (*)(NUFPAR *))PCSettingsManager::xReadProcessColourEnabled},
    {"EdgeAAEnabled",
     (void (*)(NUFPAR *))PCSettingsManager::xReadEdgeAAEnabled},
    {"SSAOEnabled", (void (*)(NUFPAR *))PCSettingsManager::xReadSSAOEnabled},
    {"AllowVendorExtensions",
     (void (*)(NUFPAR *))PCSettingsManager::xReadAllowVendorExtensions},
    {"UseHires", (void (*)(NUFPAR *))PCSettingsManager::xReadUseHires},
    {"UseHiresPending",
     (void (*)(NUFPAR *))PCSettingsManager::xReadUseHiresPending},
    {"ForceShaderModel",
     (void (*)(NUFPAR *))PCSettingsManager::xReadForceShaderModel},
    {"BloomMethod", (void (*)(NUFPAR *))Unk_00524b60},
    {"ShadowMethod", (void (*)(NUFPAR *))Unk_00524b60},
    {"SpeedBlurSupported", (void (*)(NUFPAR *))Unk_00524b60}};

// GLOBAL: LEGOBATMAN 0x0094bb90
i32 g_unk0094bb90 = 2; // config file version

// Writes the settings back to the config file (and the Hires registry value).
// FUNCTION: LEGOBATMAN 0x00524330
void PCSettingsManager::Save() {
  char buf[0x100];
  HKEY key;
  i32 value;
  FILE *fp;
  if (f408 != 0)
    return;
  fp = fopen(path, "w");
  if (fp == 0)
    return;
  fprintf(fp, "FileVersion                 %d\n", g_unk0094bb90);
  fprintf(fp, "ScreenWidth                 %d\n", screen_width);
  fprintf(fp, "ScreenHeight                %d\n", screen_height);
  fprintf(fp, "WindowWidth                 %d\n", window_width);
  fprintf(fp, "WindowHeight                %d\n", window_height);
  fprintf(fp, "WindowLeft                  %d\n", window_left);
  fprintf(fp, "WindowTop                   %d\n", window_top);
  fprintf(fp, "ScreenRefreshRate           %d\n", screen_refresh_rate);
  fprintf(fp, "VerticalSync                %d\n", vertical_sync);
  fprintf(fp, "FSAA                        %d\n", fsaa);
  fprintf(fp, "Widescreen                  %d\n", widescreen);
  fprintf(fp, "TextureQuality              %d\n", texture_quality);
  fprintf(fp, "ForceMultithreadedD3D       %d\n", force_multithreaded_d3d);
  fprintf(fp, "IgnoreVendorPresets         %d\n", ignore_vendor_presets);
  fprintf(fp, "SFXVolume                   %d\n", sfx_volume);
  fprintf(fp, "MusicVolume                 %d\n", music_volume);
  fprintf(fp, "MasterVolume                %d\n", master_volume);
  fprintf(fp, "MusicEnabled                %d\n", music_enabled != 0);
  fprintf(fp, "MouseSensitivity            %d\n", mouse_sensitivity);
  fprintf(fp, "InvertY                     %d\n", invert_y);
  fprintf(fp, "Vibration                   %d\n", vibration);
  fprintf(fp, "BloomEnabled                %d\n", bloom_enabled != 0);
  fprintf(fp, "DofEnabled                  %d\n", dof_enabled != 0);
  fprintf(fp, "DesiredShadowMethod         %d\n", desired_shadow_method);
  fprintf(fp, "ShadowsEnabled              %d\n", shadows_enabled != 0);
  fprintf(fp, "DesiredDynamicLightQuality  %d\n",
          desired_dynamic_light_quality);
  fprintf(fp, "SpeedBlurEnabled            %d\n", speed_blur_enabled != 0);
  fprintf(fp, "ProcessColourEnabled        %d\n", process_colour_enabled != 0);
  fprintf(fp, "EdgeAAEnabled               %d\n", edge_aa_enabled != 0);
  fprintf(fp, "SSAOEnabled                 %d\n", ssao_enabled != 0);
  fprintf(fp, "AllowVendorExtensions       %d\n", allow_vendor_extensions != 0);
  fprintf(fp, "UseHires                    %d\n", use_hires != 0);
  fprintf(fp, "UseHiresPending             %d\n", use_hires_pending != 0);
  fprintf(fp, "ForceShaderModel            %d\n", force_shader_model);
  if (registry_key != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, registry_key);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 2, &key) == 0) {
      value = use_hires_pending != 0;
      RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
      RegCloseKey(key);
    }
  }
  fclose(fp);
}

// FUNCTION: LEGOBATMAN 0x00524df0
void PCSettingsManager::Load() {
  char buf[0x104];
  HKEY key;
  unsigned long size;
  u32 value;
  NUFPAR *fp;
  if (f408 != 0)
    return;
  fp = NuFParCreate(path);
  if (fp == 0) {
    NuFileGetAppDirectory(buf);
    strcat(buf, "pcconfig.txt");
    fp = NuFParCreate(buf);
    if (fp == 0) {
      ApplyDefaults();
      Save();
      return;
    }
  }
  NuFParPushCom(fp, g_pcConfigKeywords);
  NuFParGetLine(fp);
  while (*fp->line_buf != 0) {
    NuFParGetWord(fp);
    NuFParInterpretWord(fp);
    NuFParGetLine(fp);
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)fp);
  if (use_hires_pending != use_hires)
    use_hires = use_hires_pending;
  if (registry_key != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, registry_key);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        use_hires = value == 1;
        use_hires_pending = value == 1;
      }
      RegCloseKey(key);
    }
  }
  ValidateSettings();
}

// FUNCTION: LEGOBATMAN 0x00524140
void PCSettingsManager::ApplyDefaults() {
  char buf[0x100];
  HKEY key;
  unsigned long size;
  i32 value;
#ifdef LB1_GOG // GOG's defaults stop at 1024x768
  screen_width = (u32)d3dCore.desktop_mode.Width > 1024
                     ? 1024
                     : d3dCore.desktop_mode.Width;
  screen_height = (u32)d3dCore.desktop_mode.Width > 1024
                      ? 768
                      : d3dCore.desktop_mode.Height;
  window_width = 1024;
  window_height = 768;
#else
  struct Res {
    i32 w, h;
  };
  screen_width = d3dCore.desktop_mode.Width;
  screen_height = d3dCore.desktop_mode.Height;
  *(Res *)&window_width = *(Res *)&screen_width;
#endif
  window_left = 0;
  window_top = 0;
  screen_refresh_rate = d3dCore.desktop_mode.RefreshRate;
  vertical_sync = 0;
  fsaa = 0;
  widescreen = d3dCore.DetermineNominalAspectRatio(d3dCore.desktop_mode.Width,
                                                   d3dCore.desktop_mode.Height);
  sfx_volume = 10;
  master_volume = 10;
  mouse_sensitivity = 10;
  texture_quality = 1;
  force_multithreaded_d3d = 0;
  ignore_vendor_presets = 0;
  f43c = 1;
  music_volume = 8;
  music_enabled = 1;
  invert_y = 0;
  vibration = 0;
  bloom_enabled = 1;
  dof_enabled = 1;
  shadow_method = 2;
  desired_shadow_method = 2;
  shadows_enabled = 1;
  dynamic_light_quality = 2;
  desired_dynamic_light_quality = 2;
  speed_blur_enabled = 1;
  process_colour_enabled = 1;
  edge_aa_enabled = 0;
  ssao_enabled = 0;
  allow_vendor_extensions = 1;
  use_hires = 1;
  use_hires_pending = 1;
  if (registry_key != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, registry_key);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        use_hires = value == 1;
        use_hires_pending = value == 1;
      }
      RegCloseKey(key);
    }
  }
  force_shader_model = 0;
}

// FUNCTION: LEGOBATMAN 0x00524fc0
static __declspec(noinline) void FUN_00524fc0(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = w;
}

// Keeps FUN_00524fc0 alive and static until its caller is in this file.
void Unk_InlineUser_00524fc0(f32 *out, const f32 *v) {
  FUN_00524fc0(out, v[0], v[1], v[2], v[3]);
}

// FUNCTION: LEGOBATMAN 0x00524fe0
void Unk_00524fe0(void) {}

// GLOBAL: LEGOBATMAN 0x0094aa98
char **g_unk0094aa98 = (char **)&g_unk00946ca0;
