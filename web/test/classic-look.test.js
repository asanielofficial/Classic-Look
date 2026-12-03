import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import {
  makePalette, themes, colourChoices, find, contains, addTheme, addColourChoice, contrastRatio, withAccent,
  loadThemes, loadChoice, saveChoice, applyToDocument, resolve, toHex, parseColour, isDark, tokenNames,
} from '../src/classic-look.js';

const spec = (name) => readFileSync(new URL('../../spec/' + name, import.meta.url), 'utf8');
const golden = JSON.parse(spec('golden.json'));

test('matches the JUCE palettes exactly', () => {
  let compared = 0;
  for (const g of golden.palettes) {
    const p = makePalette(g.theme, g.mode === 'dark', g.colour);
    const got = {};
    for (const k of tokenNames) if (p[k]) got[k] = toHex(p[k]);
    assert.deepEqual(got, g.tokens, `${g.theme} ${g.mode} ${g.colour}`);
    compared += Object.keys(g.tokens).length;
  }
  assert.equal(golden.palettes.length, 42);
  assert.ok(compared > 700);
});

test('built-ins', () => {
  assert.equal(themes().length, 3);
  assert.equal(colourChoices().length, 7);
  assert.equal(find('nonsense', true).id, 'classic');
  assert.equal(makePalette('nonsense', false, 'nonsense').id, 'classic');
  assert.ok(isDark(find('luna', true)) && !isDark(find('luna', false)));
  assert.ok(Math.abs(contrastRatio(parseColour('#000000'), parseColour('#ffffff')) - 21) < 0.01);
});

test('the shipped theme file and example load; bad files change nothing', () => {
  const before = themes().length;
  loadThemes(spec('themes.json'));
  assert.equal(themes().length, before);
  loadThemes(spec('examples/plum.json'));
  assert.ok(contains('plum'));
  assert.equal(find('plum').name, 'Plum');
  assert.equal(toHex(find('plum').face), '#f4eef6');
  assert.equal(toHex(find('plum').window), toHex(find('aero').window));
  assert.equal(toHex(find('plum').selection), '#7b2d8e');

  const count = themes().length;
  for (const bad of ['{', '{}', '{"themes":[{}]}', '{"version":2,"themes":[]}', '{"themes":[{"id":"a","base":"nope"}]}',
    '{"themes":[{"id":"a","style":"flat"}]}', '{"themes":[{"id":"a","light":{"fase":"#000000"}}]}',
    '{"themes":[{"id":"a","light":{"face":"red"}}]}', '{"themes":[{"id":"a","light":5}]}',
    '{"themes":[{"id":"good"},{"id":"a","accent":"#12"}]}', '{"colours":5}',
    '{"colours":[{"id":"default","value":"#000000"}]}', '{"colours":[{"id":"pink","value":"pink"}]}',
    '{"colours":[{"id":"pink","value":"#ff00aa"}],"themes":[{}]}'])
    assert.throws(() => loadThemes(bad), undefined, bad);
  assert.equal(themes().length, count);
  assert.ok(!contains('good') && !contains('a') && !colourChoices().some((c) => c.id === 'pink'));
});

test('colours and extra themes', () => {
  loadThemes('{"colours":[{"id":"pink","name":"Pink","value":"#c2185b"}]}');
  assert.equal(toHex(makePalette('luna', false, 'pink').selection), '#c2185b');
  const held = find('classic');
  loadThemes('{"themes":[{"id":"berry","base":"aero","accent":"#7b2d8e","dark":{"selection":"#112233"}},{"id":"berry2","base":"berry","light":{"tooltip":"#80ff0000"}}]}');
  assert.equal(held, find('classic'));
  assert.equal(toHex(find('berry', true).selection), '#112233');
  assert.equal(toHex(find('berry2').tooltip), '#80ff0000');
  addColourChoice({ id: 'default', colour: parseColour('#ff0000') });
  assert.equal(colourChoices()[0].colour, null);
  const mine = withAccent(find('luna'), parseColour('#008080'));
  addTheme({ ...mine, id: 'mine', name: 'Mine' }, withAccent(find('luna', true), parseColour('#008080')));
  assert.equal(find('mine', true).name, 'Mine');
});

test('every combination keeps text readable', () => {
  for (const t of themes()) for (const dark of [false, true]) for (const c of colourChoices()) {
    const p = makePalette(t.id, dark, c.id);
    if (c.id !== 'default') assert.ok(contrastRatio(p.selection, p.selectionText) >= 4.5, `${t.id} ${c.id}`);
  }
});

test('saving and applying', () => {
  const store = new Map();
  const storage = { getItem: (k) => store.get(k) ?? null, setItem: (k, v) => store.set(k, v) };
  assert.deepEqual(loadChoice(storage), { theme: 'classic', darkMode: false, colour: 'default' });
  saveChoice({ theme: 'luna', darkMode: true, colour: 'purple' }, storage);
  assert.deepEqual(loadChoice(storage), { theme: 'luna', darkMode: true, colour: 'purple' });
  assert.deepEqual(loadChoice({ getItem() { throw new Error('blocked'); } }), { theme: 'classic', darkMode: false, colour: 'default' });

  const props = {}, attrs = {};
  const root = { style: { setProperty: (k, v) => { props[k] = v; } }, setAttribute: (k, v) => { attrs[k] = v; } };
  applyToDocument({ theme: 'aero', darkMode: true, colour: 'green' }, root);
  assert.equal(props['--selection'], '#3a7d32');
  assert.equal(props['--selection-text'], '#ffffff');
  assert.equal(props['--color-scheme'] ?? props['color-scheme'], 'dark');
  assert.ok(props['--button-outline'] && props['--tooltip-outline']);
  assert.deepEqual(attrs, { 'data-theme': 'aero', 'data-style': 'aero', 'data-mode': 'dark', 'data-colour': 'green' });
  assert.equal(Object.keys(resolve(find('classic'))).length, tokenNames.length + 3);
});
