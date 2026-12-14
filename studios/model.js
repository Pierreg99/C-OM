"use strict";
const StudioModel = (() => {
  function search(areas, query) {
    const q = query.trim().toLowerCase();
    return areas.filter(a => [a.id,a.title,a.desc].join(" ").toLowerCase().includes(q));
  }
  function lesson(id, lang) {
    if (!/^(system|embedded|game|desktop|mobile|ai|backend|network|security|graphics|compiler|devops)$/.test(id)) throw new Error("invalid domain");
    if (!["de","en"].includes(lang)) throw new Error("invalid language");
    return "../masterclass/" + lang + "/" + id + ".md";
  }
  function command(dialect, sample) {
    if (!["answer","variables"].includes(sample)) throw new Error("invalid sample");
    if (dialect === "cplus") return "python3 experimental/compiler.py cplus experimental/c-plus/" + sample + ".cplus answer.c";
    if (dialect === "csharp2") return "python3 experimental/compiler.py csharp2 experimental/c-double-sharp/" + sample + ".csharp2 Program.cs";
    throw new Error("invalid dialect");
  }
  return {search, lesson, command};
})();
if (typeof module !== "undefined") module.exports = StudioModel;
