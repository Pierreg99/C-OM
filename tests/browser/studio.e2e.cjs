"use strict";
const {test,before,after}=require("node:test");
const assert=require("node:assert/strict");
const http=require("node:http");
const fs=require("node:fs/promises");
const path=require("node:path");
const {chromium}=require("playwright");
const root=path.resolve(__dirname,"../..");
let server,browser,origin;
before(async()=>{
  server=http.createServer(async(req,res)=>{
    try{
      const url=new URL(req.url,"http://127.0.0.1");
      const file=path.resolve(root,"."+decodeURIComponent(url.pathname));
      if(!file.startsWith(root+path.sep)){res.writeHead(403).end();return;}
      const bytes=await fs.readFile(file);
      const types={".html":"text/html; charset=utf-8",".js":"text/javascript; charset=utf-8",".css":"text/css; charset=utf-8",".svg":"image/svg+xml",".md":"text/plain; charset=utf-8"};
      res.writeHead(200,{"Content-Type":types[path.extname(file)]||"text/plain","X-Content-Type-Options":"nosniff"}).end(bytes);
    }catch{res.writeHead(404).end();}
  });
  await new Promise(resolve=>server.listen(0,"127.0.0.1",resolve));
  origin="http://127.0.0.1:"+server.address().port;
  browser=await chromium.launch({headless:true});
});
after(async()=>{if(browser)await browser.close();if(server)await new Promise(resolve=>server.close(resolve));});
async function open(viewport={width:1280,height:800},permissions=[]){
  const context=await browser.newContext({viewport,permissions});
  const page=await context.newPage();
  const errors=[];
  page.on("pageerror",error=>errors.push(String(error)));
  await page.goto(origin+"/studios/index.html");
  await page.locator("#catalog article").first().waitFor();
  return {context,page,errors};
}
test("catalog, language links and search recovery",async()=>{
  const {context,page,errors}=await open();
  try{
    assert.equal(await page.locator("#catalog article").count(),12);
    for(const lang of ["en","de"]){
      await page.locator("#lesson-language").selectOption(lang);
      for(const link of await page.locator("#catalog a").all()){
        const href=await link.getAttribute("href");
        const response=await context.request.get(new URL(href,page.url()).href);
        assert.equal(response.status(),200,href);
      }
    }
    await page.locator("#filter").fill("compiler");
    assert.equal(await page.locator("#count").textContent(),"2 / 12 domains");
    assert.deepEqual((await page.locator("#catalog article h2").allTextContents()).sort(),["Compiler Engineering","Security Engineering"]);
    await page.locator("#filter").fill("no-domain-42");
    assert.equal(await page.locator("#catalog article").count(),0);
    assert.ok(await page.locator("#empty").isVisible());
    await page.getByRole("button",{name:"Clear search"}).click();
    assert.equal(await page.locator("#catalog article").count(),12);
    assert.ok(await page.locator("#filter").evaluate(el=>el===document.activeElement));
    assert.deepEqual(errors,[]);
  }finally{await context.close();}
});
test("real clipboard, both dialects and sample selection",async()=>{
  const {context,page,errors}=await open(undefined,["clipboard-read","clipboard-write"]);
  try{
    for(const dialect of ["cplus","csharp2"]){
      for(const sample of ["answer","variables"]){
        await page.locator("#dialect").selectOption(dialect);
        await page.locator("#sample").selectOption(sample);
        const command=await page.locator("#command").textContent();
        assert.ok(command.includes(sample+"."+(dialect==="cplus"?"cplus":"csharp2")));
        await page.getByRole("button",{name:"Copy command"}).click();
        await page.waitForFunction(()=>document.querySelector("#status").textContent==="Copied.");
        assert.equal(await page.evaluate(()=>navigator.clipboard.readText()),command);
      }
    }
    assert.deepEqual(errors,[]);
  }finally{await context.close();}
});
test("clipboard failure offers selected text and keyboard focus",async()=>{
  const {context,page}=await open();
  try{
    await page.evaluate(()=>Object.defineProperty(navigator,"clipboard",{configurable:true,value:{writeText:async()=>{throw new Error("denied");}}}));
    await page.getByRole("button",{name:"Copy command"}).click();
    await page.waitForFunction(()=>document.querySelector("#status").textContent.startsWith("Clipboard unavailable"));
    assert.equal(await page.evaluate(()=>document.activeElement.id),"command");
    assert.equal(await page.evaluate(()=>window.getSelection().toString()),await page.locator("#command").textContent());
  }finally{await context.close();}
});
test("mobile viewport, labels, keyboard navigation and visible focus",async()=>{
  const {context,page,errors}=await open({width:390,height:844});
  try{
    assert.ok(await page.evaluate(()=>document.documentElement.scrollWidth<=window.innerWidth));
    assert.equal(await page.locator("main").count(),1);
    assert.equal(await page.getByRole("heading",{level:1}).count(),1);
    for(const id of ["filter","lesson-language","dialect","sample"]){
      assert.equal(await page.locator('label[for="'+id+'"]').count(),1);
    }
    await page.keyboard.press("Tab");
    assert.equal(await page.evaluate(()=>document.activeElement.getAttribute("href")),"#main");
    await page.keyboard.press("Enter");
    assert.equal(await page.evaluate(()=>document.activeElement.id),"main");
    await page.keyboard.press("Tab");
    assert.equal(await page.evaluate(()=>document.activeElement.id),"filter");
    assert.equal(await page.locator("#filter").evaluate(el=>getComputedStyle(el).outlineStyle),"solid");
    assert.deepEqual(errors,[]);
  }finally{await context.close();}
});
