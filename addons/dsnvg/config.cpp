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

    // DSNVG - Dual Sensor Night Vision Goggles
    // Basees sur les ACE_NVG_Wide (lunettes NVG grand angle generation 4 d'ACE3) :
    // on herite de leur modele/optique/framework de rendu (bords, flou, generation),
    // et on ajoute par-dessus un second capteur thermique (TI) natif Arma 3 ainsi
    // qu'une action de fusion des deux capteurs.
    class DSNVG_NVGoggles: ACE_NVG_Wide
    {
        scope = 2;
        weaponPoolAvailable = 1;
        author = "Chatnoir";
        _generalMacro = "DSNVG_NVGoggles";
        displayName = "DSNVG (Dual Sensor Night Vision Goggles)";
        descriptionShort = "Lunettes de vision nocturne a double capteur, basees sur les ACE NVG grand angle : intensification de lumiere (NVG) et imagerie thermique (TI). "
            + "Changez de mode avec la touche 'Changer mode de vision'. Une action supplementaire permet d'activer la fusion des deux capteurs.";

        class ItemInfo: ItemInfo
        {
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
        descriptionShort = "Variante White Phosphor du DSNVG : meme lunettes grand angle a double capteur, avec un rendu blanc/gris (moins fatiguant, meilleur contraste) au lieu du phosphore vert. "
            + "Changez de mode avec la touche 'Changer mode de vision'. Une action supplementaire permet d'activer la fusion des deux capteurs.";

        class ItemInfo: ItemInfo
        {
            visionMode[] = {"Normal","NVG","TI"};
            thermalMode[] = {0,1};
        };
    };
};
