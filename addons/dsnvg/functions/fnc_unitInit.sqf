/*
 * DSNVG_fnc_unitInit
 * Ajoute a chaque unite l'action "Fusion DSNVG", visible uniquement quand le
 * joueur porte les DSNVG et est en mode de vision NVG.
 *
 * Argument : [_unit] (via l'event handler CAManBase init)
 */

params ["_unit"];

if !(hasInterface) exitWith {};
if !(_unit isKindOf "CAManBase") exitWith {};

_unit addAction [
    "<t color='#3CFF3C'>Basculer fusion DSNVG</t>",
    { call DSNVG_fnc_toggleFusion; },
    nil,
    1.5,
    true,
    true,
    "",
    "(goggles player in ['DSNVG_NVGoggles','DSNVG_NVGoggles_WP']) && {currentVisionMode player == 'NVG'}",
    5,
    false,
    "",
    ""
];
