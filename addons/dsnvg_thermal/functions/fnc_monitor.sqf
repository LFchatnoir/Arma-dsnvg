/*
 * DSNVG_Thermal_fnc_monitor
 * Boucle demarree une fois au lancement de la mission (postInit) : affiche
 * l'overlay mono-tube quand le joueur porte les DSNVG et est en mode de
 * vision TI, le masque sinon. S'adapte automatiquement au changement
 * d'unite controlee (respawn, Zeus, etc.).
 */

if !(hasInterface) exitWith {};

[] spawn {
    private _shown = false;

    while {true} do {
        private _unit = player;
        private _show = !isNull _unit
            && {goggles _unit in ["DSNVG_NVGoggles","DSNVG_NVGoggles_WP"]}
            && {currentVisionMode _unit == "TI"};

        if (_show && !_shown) then {
            cutRsc ["DSNVG_MonoTubeTI", "PLAIN"];
            _shown = true;
        };
        if (!_show && _shown) then {
            cutText ["", "PLAIN"];
            _shown = false;
        };

        sleep 0.2;
    };
};
