# Arma-dsnvg

Mod Arma 3 ajoutant des **DSNVG** (Dual Sensor Night Vision Goggles) : des
lunettes de vision nocturne a double capteur combinant intensification de
lumiere (NVG) et imagerie thermique (TI), avec une action de **fusion** des
deux capteurs.

## Fonctionnalites

- Nouvel objet `DSNVG_NVGoggles`, disponible dans l'inventaire (`Glasses`),
  heritant des lunettes NVG vanilla.
- Vision native multi-capteurs via le moteur Arma 3 :
  `visionMode[] = {"Normal","NVG","TI"}` (cycle avec la touche
  "Changer de mode de vision", par defaut `N` maintenu ou configurable dans
  les options de controle).
- Mode thermique blanc chaud / noir chaud (`thermalMode[] = {0,1}`).
- Action contextuelle **"Basculer fusion DSNVG"** (menu action, touche `1`
  par defaut) : ajoute une surcouche de fusion (teinte/contraste) par-dessus
  le mode NVG pour simuler la combinaison des deux capteurs. Se desactive
  automatiquement si le mode de vision change ou si les lunettes sont
  retirees.

## Structure du mod

```
Arma-dsnvg/
├── mod.cpp
└── addons/
    └── dsnvg/
        ├── $PBOPREFIX$
        ├── config.cpp
        └── functions/
            ├── fnc_unitInit.sqf       (ajoute l'action a chaque unite)
            ├── fnc_toggleFusion.sqf   (active/desactive la fusion)
            └── fnc_disableFusion.sqf  (nettoyage de l'effet)
```

## Assets

Le config reference le modele et l'icone NVG vanilla d'Arma 3
(`\A3\Weapons_f\acc\nvg_googles.p3d` et
`\A3\weapons_f\Data\UI\gear_nvgoggles_CA.paa`) comme base fonctionnelle,
sans necessiter de nouveaux fichiers binaires (`.p3d`/`.paa`). Pour un rendu
visuel distinct :

1. Modelisez/texturez vos propres lunettes dans Object Builder (Arma 3
   Tools) ou Blender + exportateur.
2. Exportez le modele en `.p3d` dans `addons/dsnvg/data/`.
3. Convertissez vos textures en `.paa` (TexView 2 / ImageToPAA).
4. Remplacez les chemins `model` / `picture` / `uniformModel` / `modelOff`
   dans `config.cpp` par vos fichiers.

## Compilation (PBO)

Ce depot contient les sources non compilees. Pour generer le PBO :

1. Installez **Arma 3 Tools** (Steam) pour disposer d'Addon Builder, ou un
   outil tiers comme **PBO Manager** / **Mikero's Dependency Tools**
   (`makepbo`).
2. Placez le dossier `addons/dsnvg` a la racine de votre projet mod, par
   exemple `P:\dsnvg\addons\dsnvg` (lecteur virtuel `P:\` cree par
   Arma 3 Tools) — coherent avec le `$PBOPREFIX$` du depot.
3. Avec Addon Builder : source = `P:\dsnvg\addons\dsnvg`, destination =
   `@dsnvg\addons\`.
4. Le mod final doit avoir la structure :
   ```
   @dsnvg/
   ├── mod.cpp
   └── addons/
       └── dsnvg.pbo
   ```
5. Ajoutez `@dsnvg` dans le lanceur Arma 3.

## Test rapide en jeu

1. Lancez une mission d'edition (Eden Editor).
2. Donnez l'objet `DSNVG_NVGoggles` a votre unite (Inventaire > glisser
   l'objet, ou `this addItem "DSNVG_NVGoggles"; player linkItem "DSNVG_NVGoggles";`
   dans le champ init).
3. La nuit, changez de mode de vision (NVG/TI), puis testez l'action
   "Basculer fusion DSNVG" dans le menu action.
