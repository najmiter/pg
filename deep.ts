/**
 * Jan 24, 2026
 *
 * Compare objects' values in javascript
 *
 * Doesn't compare functions. You can say that it works in a way that if you stringified
 * the objects and compared those strings like a true javascript developer.
 *
 * Other than that, it checks all the serializable things of the object.
 *
 */

import { expect, test, describe } from "bun:test";

const o1 = { a: 12, b: 12, c: [1, 2, null, undefined, true, "💩"] };
const o2 = { a: 12, c: [1, 2, null, undefined, true, "💩"], b: 12 };

const o3 = { c: [1, 2, { f: 3, g: [2, 1] }] };
const o4 = { c: [1, 2, { f: 3, g: [1, 2] }] };

const o5 = [1, 2, 3, 4, 5];
const o6 = [1, 2, 3 /* gotem */, , 5];

const o7 = "koochi";
const o8 = "phoosi";

const o9 = new URLSearchParams({ filter: "moka", sort: "chan" });
const o10 = new URLSearchParams({ filter: "moka", sort: "chain" });
const o11 = new URLSearchParams({ sort: "chan", filter: "moka" });

const o12 = new FormData();
o12.set("name", "cutie");
o12.set("reason", "patootie");
const o13 = new FormData();
o13.set("name", "cutie");
o13.set("reason", "patootie");
const o14 = new FormData();
o14.set("name", "cutiee");
o14.set("reason", "patootie");

function deepThink(flana: any, dheenga: any): boolean {
    if (Array.isArray(flana)) {
        if (!Array.isArray(dheenga)) return false;
        if (flana.length !== dheenga.length) return false;

        for (const [i, el] of flana.entries()) {
            if (!deepThink(el, dheenga[i])) {
                return false;
            }
        }
    } else if (typeof flana === "object" && typeof dheenga === "object") {
        // bcz javascript
        if (flana === null) {
            return dheenga === null;
        }

        // URLSearchParams
        if (flana instanceof URLSearchParams) {
            if (dheenga instanceof URLSearchParams) {
                return deepThink(Object.fromEntries(flana.entries()), Object.fromEntries(dheenga.entries()));
            } else {
                return false; // caste ka msla bn gya. shit.
            }
        }

        // FormData - wesy ye b same e h to koi itna khas mza ni aya kr k pr chlo
        if (flana instanceof FormData) {
            if (dheenga instanceof FormData) {
                return deepThink(Object.fromEntries(flana.entries()), Object.fromEntries(dheenga.entries()));
            } else {
                return false; // phir whi caste ka msla bn gya. shit. shit!
            }
        }

        const flania = Object.entries(flana);
        const dheengia = Object.entries(dheenga);
        if (flania.length !== dheengia.length) return false; // nasl e ni wo wali phir to

        for (const [flaniKey, flaniValue] of flania) {
            if (!(flaniKey in dheenga)) return false; // wo bt e ni

            const dheengiValue = dheenga[flaniKey];
            if (!deepThink(flaniValue, dheengiValue)) {
                return false;
            }
        }
    } else {
        return flana === dheenga;
    }
    return true; // jo yaha tk pohcn gya, wo probably pohnchi hui sarkar hn! es liye ap pass hn!
}

describe("deep thought", () => {
    test("o1 === o2", () => {
        expect(deepThink(o1, o2)).toBe(true);
    });

    test("o3 === o4", () => {
        expect(deepThink(o3, o4)).toEqual(false);
    });

    test("o5 === o6", () => {
        expect(deepThink(o5, o6)).toEqual(false);
    });

    test("o7 === 'padd'", () => {
        expect(deepThink(o7, "padd")).toEqual(false); // grown up, btw
    });

    test("o8 === 'phoosi'", () => {
        expect(deepThink(o8, "phoosi")).toEqual(true); // professional programmer, btw
    });

    test("o9 === o10", () => {
        expect(deepThink(o9, o10)).toEqual(false);
    });

    test("o9 === o11", () => {
        expect(deepThink(o9, o11)).toEqual(true);
    });

    test("o12 === o13", () => {
        expect(deepThink(o12, o13)).toEqual(true);
    });

    test("o12 === o14", () => {
        expect(deepThink(o12, o14)).toEqual(false);
    });
});
