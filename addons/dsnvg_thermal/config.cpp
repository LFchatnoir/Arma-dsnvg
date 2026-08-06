#define _ARMA_

#include "\a3\ui_f\hpp\definesSafezone.inc"

class CfgPatches
{
    class DSNVG_Thermal
    {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.00;
        // Depend a la fois du premier addon (qui definit DSNVG_NVGoggles) et
        // d'ACE nightvision (dont on reutilise le masque mono-tube existant).
        requiredAddons[] = {"DSNVG_Main","ace_nightvision"};
        author = "Chatnoir";
        version = "1.0.0";
        versionStr = "1.0.0";
        versionAr[] = {1,0,0};
    };
};

class CfgFunctions
{
    class DSNVG_Thermal
    {
        class Main
        {
            file = "dsnvg\addons\dsnvg_thermal\functions";
            class monitor { postInit = 1; };
        };
    };
};

class RscPicture;

// Overlay plein ecran affichant le masque mono-tube (reutilise l'asset ACE
// existant) par-dessus le rendu thermique (TI) natif, pour donner
// l'impression d'un second capteur en tube unique superpose au grand angle
// NVG des DSNVG.
class RscTitles
{
    class DSNVG_MonoTubeTI
    {
        idd = -1;
        duration = 1e9;
        fadein = 0;
        fadeout = 0;
        name = "DSNVG_MonoTubeTI";
        controlsBackground[] = {};
        objects[] = {};
        class controls
        {
            class Mask: RscPicture
            {
                idc = -1;
                // Masque mono-tube deja fourni par ACE3 (nightvision addon),
                // utilise pour ACE_NVG_Monocular : cercle transparent unique
                // sur fond noir.
                text = "\z\ace\addons\nightvision\data\nvg_mask_4096.paa";
                colorText[] = {0,0,0,1};
                x = SafezoneX;
                y = SafezoneY;
                w = SafezoneW;
                h = SafezoneH;
            };
        };
    };
};
