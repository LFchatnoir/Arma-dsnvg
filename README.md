# Arma-dsnvg

Mod Arma 3 par **Chatnoir**, ajoutant des **DSNVG** (Dual Sensor Night Vision
Goggles) : des lunettes de vision nocturne a double capteur, basees sur les
**ACE_NVG_Wide** (NVG grand angle generation 4 d'ACE3), combinant
intensification de lumiere (NVG) et imagerie thermique (TI), avec une action
de **fusion** des deux capteurs.

## Dependances

- **CBA_A3** et **ACE3** (addon `ace_nightvision`) doivent etre charges
  avant `@dsnvg`, car `DSNVG_NVGoggles` herite directement de la classe
  `ACE_NVG_Wide` (fichier `addons/nightvision/CfgWeapons.hpp` d'ACE3).

## Fonctionnalites

- Nouvel objet `DSNVG_NVGoggles`, heritant de `ACE_NVG_Wide` : il recupere
  donc le modele/optique grand angle, le masque de bord, le flou et le
  rendu "generation 4" du framework de vision nocturne d'ACE3.
- Variante **`DSNVG_NVGoggles_WP`** (White Phosphor), heritant de
  `ACE_NVG_Wide_WP` : meme lunettes grand angle, mais avec le preset
  d'affichage blanc/gris d'ACE (`NVG_WHITE_PRESET`) au lieu du phosphore
  vert classique.
- Vision native multi-capteurs via le moteur Arma 3, ajoutee par-dessus le
  rendu NVG d'ACE :
  `visionMode[] = {"Normal","NVG","TI"}` (cycle avec la touche
  "Changer de mode de vision", configurable dans les options de controle).
- Mode thermique blanc chaud / noir chaud (`thermalMode[] = {0,1}`).
- Action contextuelle **"Basculer fusion DSNVG"** (menu action, touche `1`
  par defaut) : ajoute une surcouche de fusion (teinte/contraste) par-dessus
  le mode NVG pour simuler la combinaison des deux capteurs. Se desactive
  automatiquement si le mode de vision change ou si les lunettes sont
  retirees.
- **Overlay mono-tube en mode TI** (second addon `dsnvg_thermal`) : quand le
  joueur equipe les DSNVG (verte ou WP) passe en mode thermique, un masque
  circulaire mono-tube (asset deja fourni par ACE3 pour ses lunettes
  monoculaires) s'affiche par-dessus le rendu TI plein ecran, pour donner
  l'impression d'un second capteur en tube unique superpose au grand angle
  NVG. C'est une approximation visuelle (vignette), pas une vraie fusion
  d'image en temps reel — le moteur Arma 3 ne permet pas de superposer deux
  flux camera simultanes sur du gear porte par un personnage (voir section
  "Limites techniques").

## Structure du mod

```
Arma-dsnvg/
├── mod.cpp
└── addons/
    ├── dsnvg/
    │   ├── $PBOPREFIX$
    │   ├── config.cpp
    │   └── functions/
    │       ├── fnc_unitInit.sqf       (ajoute l'action a chaque unite)
    │       ├── fnc_toggleFusion.sqf   (active/desactive la fusion)
    │       └── fnc_disableFusion.sqf  (nettoyage de l'effet)
    └── dsnvg_thermal/
        ├── $PBOPREFIX$
        ├── config.cpp                (RscTitles overlay mono-tube)
        └── functions/
            └── fnc_monitor.sqf       (boucle postInit : affiche/masque l'overlay)
```

### Pourquoi un second addon ?

`dsnvg_thermal` est separe de `dsnvg` pour rester modulaire : il ne
contient aucun objet, seulement l'effet visuel du mode TI. On peut donc le
desactiver independamment (par ex. pour comparer avec/sans overlay) sans
toucher a l'objet `DSNVG_NVGoggles` lui-meme. **Il n'a aucune dependance
config sur `dsnvg`** : la detection se fait par simple comparaison du nom
de classe (`"DSNVG_NVGoggles"`) en script, pas par heritage de config,
donc les deux addons peuvent etre charges independamment l'un de l'autre
(y compris `dsnvg_thermal` seul, sans `dsnvg`, si un jour vous voulez
l'appliquer a un autre objet). Sa seule vraie dependance externe reste
`ace_nightvision`, dont il reutilise l'asset `data\nvg_mask_4096.paa`.

## Limites techniques

Le "PiP" (picture-in-picture) des vehicules (ecran de tourelleur, camera
UAV) repose sur `RenderTargets`, une fonctionnalite de `CfgVehicles` qui
texture un ecran modelise en 3D avec le flux d'une camera secondaire. Les
lunettes NVG sont un objet `CfgWeapons` (accessoire porte), pas un objet-
monde avec un ecran modelise — il n'existe pas de config pour accrocher un
`RenderTargets` a un item porte par le personnage. `dsnvg_thermal` ne fait
donc pas une vraie fusion camera-dans-camera : c'est un masque/vignette
statique affiche par-dessus le rendu TI plein ecran existant.

## Assets

`DSNVG_NVGoggles` n'a pas de `model`/`picture` propres dans `config.cpp` :
ils sont herites directement d'`ACE_NVG_Wide`, donc aucun fichier binaire
(`.p3d`/`.paa`) n'est necessaire pour que le mod fonctionne. Pour un rendu
visuel distinct de l'ACE_NVG_Wide d'origine :

1. Modelisez/texturez vos propres lunettes dans Object Builder (Arma 3
   Tools) ou Blender + exportateur.
2. Exportez le modele en `.p3d` dans `addons/dsnvg/data/`.
3. Convertissez vos textures en `.paa` (TexView 2 / ImageToPAA).
4. Ajoutez `model` / `picture` / `uniformModel` / `modelOff` dans la classe
   `DSNVG_NVGoggles` de `config.cpp` pour surcharger ceux herites d'ACE.

Il est aussi possible de decliner des variantes de faction en heritant de
`ACE_NVG_Wide_Black` (OPFOR) ou `ACE_NVG_Wide_Green` (INDEP), comme le fait
ACE3 lui-meme.

## Compilation (PBO)

Ce depot contient les sources non compilees. Pour generer le PBO :

1. Installez **Arma 3 Tools** (Steam) pour disposer d'Addon Builder, ou un
   outil tiers comme **PBO Manager** / **Mikero's Dependency Tools**
   (`makepbo`).
2. Placez le dossier `addons/` a la racine de votre projet mod, par exemple
   `P:\dsnvg\addons\` (lecteur virtuel `P:\` cree par Arma 3 Tools) —
   coherent avec le `$PBOPREFIX$` de chaque addon du depot.
3. Avec Addon Builder, compilez **chaque sous-dossier** separement :
   `P:\dsnvg\addons\dsnvg` puis `P:\dsnvg\addons\dsnvg_thermal`, destination
   `@dsnvg\addons\` pour les deux.
4. Le mod final doit avoir la structure :
   ```
   @dsnvg/
   ├── mod.cpp
   └── addons/
       ├── dsnvg.pbo
       └── dsnvg_thermal.pbo
   ```
5. Ajoutez `@dsnvg` dans le lanceur Arma 3, **apres** `@CBA_A3` et `@ace`.

## Test rapide en jeu

1. Lancez Arma 3 avec `@CBA_A3`, `@ace`, puis `@dsnvg`.
2. Lancez une mission d'edition (Eden Editor).
3. Donnez l'objet `DSNVG_NVGoggles` (ou `DSNVG_NVGoggles_WP` pour la
   variante White Phosphor) a votre unite (Inventaire > glisser l'objet, ou
   `this addItem "DSNVG_NVGoggles"; player linkItem "DSNVG_NVGoggles";`
   dans le champ init).
4. La nuit, changez de mode de vision (NVG/TI), puis testez l'action
   "Basculer fusion DSNVG" dans le menu action.
