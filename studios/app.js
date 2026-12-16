"use strict";
const areas = [{"id":"system","title":"System Engineering","desc":"C SDK, checked arithmetic and CMake","path":"sdk/src/cfamily.c"},{"id":"embedded","title":"Embedded Engineering","desc":"Host tick/LED simulation (no real hardware)","path":"languages/embedded-c/main.c"},{"id":"game","title":"Game Engineering","desc":"Fixed-step motion and collision example","path":"engineering/examples.cpp"},{"id":"desktop","title":"Desktop Engineering","desc":"Offline browser-based Studio; no native desktop shell","path":"studios/index.html"},{"id":"mobile","title":"Mobile Engineering","desc":"Portable C ABI; Android/iOS device integration planned","path":"sdk/include/cfamily.h"},{"id":"ai","title":"AI Engineering","desc":"Tiny linear classifier inference and CUDA smoke example","path":"engineering/examples.cpp"},{"id":"backend","title":"Backend Engineering","desc":"ASP.NET health and checked-add API","path":"engineering/backend/Program.cs"},{"id":"network","title":"Network Engineering","desc":"Loopback TCP request/reply with timeout","path":"engineering/network/loopback.py"},{"id":"security","title":"Security Engineering","desc":"Bounds and overflow checks; negative compiler tests","path":"tests/test_compiler.py"},{"id":"graphics","title":"Graphics Engineering","desc":"GLSL triangle and HLSL pixel shader","path":"shaders/triangle.vert"},{"id":"compiler","title":"Compiler Engineering","desc":"Bounded C+ and C## transpiler","path":"experimental/compiler.py"},{"id":"devops","title":"DevOps Engineering","desc":"Cross-platform CI and CMake installation","path":".github/workflows/ci.yml"}];
const $ = id => document.getElementById(id);
function render() {
  const query = $("filter").value.trim().toLowerCase();
  const matches = StudioModel.search(areas,query);
  $("catalog").replaceChildren();
  for (const a of matches) {
    const card = document.createElement("article");
    const title = document.createElement("h2"); title.textContent = a.title;
    const desc = document.createElement("p"); desc.textContent = a.desc;
    const link = document.createElement("a"); link.href = "../" + a.path; link.textContent = "Open source / guide";
    const lesson = document.createElement("a"); lesson.href = StudioModel.lesson(a.id,$("lesson-language").value); lesson.textContent = " · Masterclass";
    link.setAttribute("aria-label", "Open source: " + a.title);
    lesson.setAttribute("aria-label", "Masterclass: " + a.title);
    card.append(title,desc,link,lesson); $("catalog").append(card);
  }
  $("count").textContent = matches.length + " / " + areas.length + " domains";
  $("empty").hidden = matches.length !== 0;
}
function command() {
  $("command").textContent = StudioModel.command($("dialect").value,$("sample").value);
}
$("filter").addEventListener("input",render);
$("clear").addEventListener("click",() => { $("filter").value = ""; render(); $("filter").focus(); });
$("dialect").addEventListener("change",command);
$("sample").addEventListener("change",command);
$("lesson-language").addEventListener("change",render);
$("copy").addEventListener("click",async () => {
  try { await navigator.clipboard.writeText($("command").textContent); $("status").textContent="Copied."; }
  catch { const range = document.createRange(); range.selectNodeContents($("command")); const selection = window.getSelection(); if (selection) { selection.removeAllRanges(); selection.addRange(range); } $("command").focus(); $("status").textContent="Clipboard unavailable; select and copy the command manually."; }
});
render(); command();
