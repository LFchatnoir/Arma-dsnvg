#define _ARMA_

class CfgPatches
{
    class DSNVG_Main
    {
        units[] = {};
        weapons[] = {"DSNVG_NVGoggles"};
        requiredVersion = 2.00;
        requiredAddons[] = {"A3_Weapons_F","A3_Characters_F"};
        author = "DSNVG Team";
        authorUrl = "https://github.com/charpeneljulien-rgb/arma-dsnvg";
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
    class Glasses;
    class NVGoggles: Glasses {};

    // DSNVG - Dual Sensor Night Vision Goggles
    // Reutilise le modele/texture vanilla A3 comme base ; remplacez "model" et
    // "picture" par vos propres assets (p3d/paa) pour un rendu visuel unique.
    class DSNVG_NVGoggles: NVGoggles
    {
        scope = 2;
        weaponPoolAvailable = 1;
        author = "DSNVG Team";
        _generalMacro = "DSNVG_NVGoggles";
        displayName = "DSNVG (Dual Sensor Night Vision Goggles)";
        descriptionShort = "Lunettes de vision nocturne a double capteur : intensification de lumiere (NVG) et imagerie thermique (TI). "
            + "Changez de mode avec la touche 'Changer mode de vision'. Une action supplementaire permet d'activer la fusion des deux capteurs.";
        model = "\A3\Weapons_f\acc\nvg_googles.p3d";
        picture = "\A3\weapons_f\Data\UI\gear_nvgoggles_CA.paa";

        class ItemInfo: ItemInfo
        {
            uniformModel = "\A3\Characters_F\Common\NVG\nvg";
            modelOff = "\A3\Weapons_f\acc\nvg_googles_off.p3d";
            mass = 40;

            // Coeur du "dual sensor" : le moteur Arma 3 permet de cycler entre
            // plusieurs modes de vision natifs sur un meme objet.
            visionMode[] = {"Normal","NVG","TI"};
            thermalMode[] = {0,1}; // 0 = white hot, 1 = black hot
        };
    };
};
