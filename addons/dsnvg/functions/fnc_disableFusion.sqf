/*
 * DSNVG_fnc_disableFusion
 * Desactive et nettoie l'effet de fusion DSNVG du joueur local.
 */

private _unit = player;
private _ppEffect = _unit getVariable ["dsnvg_fusionEffect", objNull];

if (!isNull _ppEffect) then {
    _ppEffect ppEffectEnable false;
    ppEffectDestroy _ppEffect;
};

_unit setVariable ["dsnvg_fusionEffect", objNull];
