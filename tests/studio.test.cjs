const test = require("node:test");
const assert = require("node:assert/strict");
const model = require("../studios/model.js");
test("search is case-insensitive and trimmed", () => {
  const areas = [{id:"gpu",title:"GPU",desc:"Graphics"},{id:"network",title:"Network",desc:"TCP"}];
  assert.deepEqual(model.search(areas," GPU "),[areas[0]]);
  assert.equal(model.search(areas,"").length,2);
});
test("lesson links use allowed domains and languages", () => {
  assert.equal(model.lesson("compiler","de"),"../masterclass/de/compiler.md");
  assert.throws(()=>model.lesson("../secret","en"));
  assert.throws(()=>model.lesson("compiler","../"));
});
test("command templates reject arbitrary arguments", () => {
  assert.match(model.command("cplus","variables"),/variables\.cplus answer\.c$/);
  assert.match(model.command("csharp2","answer"),/answer\.csharp2 Program\.cs$/);
  assert.throws(()=>model.command("cplus","; rm"));
  assert.throws(()=>model.command("other","answer"));
});
