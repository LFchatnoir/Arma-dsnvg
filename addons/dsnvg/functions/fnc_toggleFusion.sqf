/*
 * DSNVG_fnc_toggleFusion
 * Active/desactive une surcouche visuelle "fusion" (teinte verte accentuee +
 * contraste) simulant la combinaison capteur NVG + thermique du DSNVG.
 * Se desactive automatiquement si les lunettes sont retirees ou si le mode
 * de vision change.
 */

private _unit = player;
private _ppEffect = _unit getVariable ["dsnvg_fusionEffect", objNull];

if (isNull _ppEffect) then {
    _ppEffect = ppEffectCreate ["ColorCorrections", 4200];
    _ppEffect ppEffectAdjust [1.05, 1.1, 0, [0, 1, 0, 0.12], [0, 0, 0, 0], [1.2, 1.05, 1, 0]];
    _ppEffect ppEffectCommit 0.4;
    _ppEffect ppEffectEnable true;

    _unit setVariable ["dsnvg_fusionEffect", _ppEffect];

    // Coupe automatiquement la fusion si les lunettes sont retirees ou si le
    // mode de vision change.
    [_unit] spawn {
        params ["_unit"];
        waitUntil {
            sleep 0.5;
            (isNull _unit)
            || {goggles _unit != "DSNVG_NVGoggles"}
            || {currentVisionMode _unit != "NVG"}
            || {isNull (_unit getVariable ["dsnvg_fusionEffect", objNull])}
        };
        if (!isNull _unit) then { [] call DSNVG_fnc_disableFusion; };
    };

    hint "DSNVG Fusion : ACTIVEE";
} else {
    [] call DSNVG_fnc_disableFusion;
    hint "DSNVG Fusion : DESACTIVEE";
};
