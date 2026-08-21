#define _ARMA_

class CfgPatches
{
    class DSNVG_Main
    {
        units[] = {};
        weapons[] = {"DSNVG_NVGoggles","DSNVG_NVGoggles_WP"};
        requiredVersion = 2.00;
        requiredAddons[] = {"A3_Weapons_F","A3_Characters_F","ace_nightvision"};
        author = "Chatnoir";
        version = "1.0.0";
        versionStr = "1.0.0";
        versionAr[] = {1,0,0};
    };
};

class CfgFunctions
{
    class DSNVG
    {
        class Main
        {
            file = "dsnvg\addons\dsnvg\functions";
            class unitInit {};
            class toggleFusion {};
            class disableFusion {};
        };
    };
};

// Ajout de l'action "Fusion DSNVG" a chaque unite au lancement de la mission.
class CfgVehicles
{
    class Man;
    class CAManBase: Man
    {
        class EventHandlers
        {
            DSNVG_init = "[_this select 0] call DSNVG_fnc_unitInit";
        };
    };
};

class CfgWeapons
{
    class ACE_NVG_Wide;    // NVG grand angle (gen 4, phosphore vert) d'ACE3
    class ACE_NVG_Wide_WP; // meme NVG, preset White Phosphor (blanc/gris)
    class InventoryGlassesItem_Base_F; // classe ItemInfo vanilla pour les lunettes/NVG

    // DSNVG - Dual Sensor Night Vision Goggles
    // Basees sur les ACE_NVG_Wide (lunettes NVG grand angle generation 4 d'ACE3) :
    // on herite de leur modele/optique/framework de rendu (bords, flou, generation),
    // et on ajoute par-dessus un second capteur thermique (TI) natif Arma 3 ainsi
    // qu'une action de fusion des deux capteurs.
    //
    // ItemInfo est redeclare explicitement depuis InventoryGlassesItem_Base_F
    // (la classe vanilla d'A3, toujours chargee) plutot que via "ItemInfo: ItemInfo"
    // en remontant la chaine ACE_NVG_Wide -> NVGoggles : cette derniere forme peut
    // echouer ("Undefined base class 'ItemInfo'") selon l'ordre/etat de chargement
    // des addons cote client.
    class DSNVG_NVGoggles: ACE_NVG_Wide
    {
        scope = 2;
        weaponPoolAvailable = 1;
        author = "Chatnoir";
        _generalMacro = "DSNVG_NVGoggles";
        displayName = "DSNVG (Dual Sensor Night Vision Goggles)";
        descriptionShort = "Lunettes de vision nocturne a double capteur, basees sur les ACE NVG grand angle : intensification de lumiere (NVG) et imagerie thermique (TI). Changez de mode avec la touche 'Changer mode de vision'. Une action supplementaire permet d'activer la fusion des deux capteurs.";
        // Icone d'inventaire explicite : ACE_NVG_Wide n'en definit pas de son
        // cote (herite normalement plus haut dans la chaine), donc on la fixe
        // en dur sur l'icone vanilla des lunettes NVG pour eviter tout souci.
        picture = "\A3\weapons_f\Data\UI\gear_nvgoggles_CA.paa";

        class ItemInfo: InventoryGlassesItem_Base_F
        {
            uniformModel = "\A3\Characters_F\Common\NVG\nvg";
            modelOff = "\A3\Weapons_f\acc\nvg_googles_off.p3d";
            mass = 40;
            // Type vanilla des lunettes/NVG : place l'objet dans l'emplacement
            // "lunettes" de l'inventaire (pas "jumelles"/optiques).
            type = 616;

            // Coeur du "dual sensor" : ajout du mode thermique natif Arma 3
            // par-dessus le rendu NVG grand angle herite d'ACE_NVG_Wide.
            visionMode[] = {"Normal","NVG","TI"};
            thermalMode[] = {0,1}; // 0 = white hot, 1 = black hot
        };
    };

    // Variante White Phosphor : reprend le preset blanc/gris deja fourni par
    // ACE_NVG_Wide_WP (NVG_WHITE_PRESET), plus le meme ajout de capteur TI.
    class DSNVG_NVGoggles_WP: ACE_NVG_Wide_WP
    {
        scope = 2;
        weaponPoolAvailable = 1;
        author = "Chatnoir";
        _generalMacro = "DSNVG_NVGoggles_WP";
        displayName = "DSNVG White Phosphor (Dual Sensor Night Vision Goggles)";
        descriptionShort = "Variante White Phosphor du DSNVG : meme lunettes grand angle a double capteur, avec un rendu blanc/gris (moins fatiguant, meilleur contraste) au lieu du phosphore vert. Changez de mode avec la touche 'Changer mode de vision'. Une action supplementaire permet d'activer la fusion des deux capteurs.";
        picture = "\A3\weapons_f\Data\UI\gear_nvgoggles_CA.paa";

        class ItemInfo: InventoryGlassesItem_Base_F
        {
            uniformModel = "\A3\Characters_F\Common\NVG\nvg";
            modelOff = "\A3\Weapons_f\acc\nvg_googles_off.p3d";
            mass = 40;
            type = 616;
            visionMode[] = {"Normal","NVG","TI"};
            thermalMode[] = {0,1};
        };
    };
};
