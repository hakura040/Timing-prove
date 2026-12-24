'use strict';
const samples={"01-start":"chart \"Artix-7 | FPGA startup\" {\n  // TPS65400 -> XC7A35T • design example\n  // Assumed timings, not device limits\n  scale { region boot : 0ms..16ms width 900px }\n  rail VCCINT {\n    threshold OK = 0.9V\n    0ms : 0V\n    1ms : ramp(0V -> 1V, duration=1ms)\n  }\n  rail VCCBRAM {\n    0ms : 0V\n    1ms : ramp(0V -> 1V, duration=1ms)\n  }\n  rail VCCAUX {\n    threshold OK = 1.62V\n    0ms : 0V\n    3ms : ramp(0V -> 1.8V, duration=1ms)\n  }\n  rail VCCO {\n    threshold OK = 3.07V\n    0ms : 0V\n    5ms : ramp(0V -> 3.3V, duration=1.1ms)\n  }\n  // TPS3808G33 on the 3.3 V rail\n  signal ~RESET {\n    0ms : L\n    after VCCO.cross(OK, rising) + [3ms..5ms] : H\n  }\n  signal DONE {\n    0ms : L\n    [9ms..10ms] : H\n  }\n  signal START {\n    0ms : L\n    10ms : H\n  }\n  check \"Rail order\" : (VCCAUX.cross(OK, rising) - VCCINT.cross(OK, rising)) >= 1ms\n  check \"Voltage\" : always (VCCO - VCCAUX <= 2.625V)\n  check \"Config\" : (START.rising - DONE.rising) >= 1ms\n  check \"Reset\" : (START.rising - ~RESET.rising) >= 1ms\n}\n","voltage":"chart \"Rail difference during startup\" {\n  scale { region boot : 0ms..6ms width 800px }\n  rail VCCAUX {\n    0ms : 0V\n    1ms : ramp(0V -> 1.8V, duration=2ms)\n  }\n  rail VCCO {\n    0ms : 0V\n    2ms : ramp(0V -> 3.3V, duration=1ms)\n  }\n  check \"Rail delta\" : always (VCCO - VCCAUX <= 2.625V)\n}\n","hold":"chart \"Data hold after capture\" {\n  scale { region bit : 0ns..40ns width 760px }\n  signal CLK {\n    0ns : L\n    20ns : H\n    35ns : L\n  }\n  signal DATA {\n    0ns : H\n    [21ns..25ns] : L\n  }\n  check \"Hold\" : (DATA.falling - CLK.rising) >= 2ns\n}\n","adc":"chart \"500 kSPS SAR ADC · timer to 25 MHz SPI\" {\n  scale { region sample : 0ns..2000ns width 940px }\n  signal CONVST {\n    0ns : L\n    10ns : H\n    50ns : L\n  }\n  signal BUSY {\n    0ns : L\n    after CONVST.rising + [16ns..24ns] : H\n    after BUSY.rising + [1130ns..1230ns] : L\n  }\n  signal ~CS {\n    0ns : H\n    after CONVST.rising + [1575ns..1585ns] : L\n  }\n  signal SCLK {\n    0ns : L\n    after ~CS.falling + 30ns : H\n    after SCLK.rising + 20ns : L\n  }\n  check \"Conversion guard\" : (~CS.falling - BUSY.falling) >= 20ns\n}\n","i2c":"chart \"I2C Fast-mode data setup at receiver\" {\n  scale { region bit : 0ns..2500ns width 820px }\n  signal SCL {\n    0ns : H\n    100ns : L\n    [1500ns..1550ns] : H\n    2250ns : L\n  }\n  signal SDA {\n    0ns : L\n    [1100ns..1400ns] : H\n  }\n  check \"tSU_DAT\" : (SCL.rising - SDA.rising) >= 100ns\n}\n","pmic-reset":"chart \"PMIC and active-low reset supervisor\" {\n  // Illustrative timing only. Replace values with the device specifications.\n  param t_ramp = [2ms..3ms..4ms]\n  param t_pg = [100us..200us..300us]\n  param t_reset = [10ms..12ms..15ms]\n  scale {\n    region start : 0ms..24ms width 900px\n  }\n  rail VDD (0V..3.6V) {\n    threshold V_OK = 3V\n    0ms : 0V\n    1ms : ramp(0V -> 3.3V, duration=t_ramp)\n  }\n  signal PGOOD {\n    0ms : L\n    after VDD.cross(V_OK, rising) + t_pg : H\n  }\n  signal ~RESET {\n    0ms : L\n    after PGOOD.rising + t_reset : H\n  }\n  check \"Reset hold after power good\" : (~RESET.rising - PGOOD.rising) >= 10ms\n  check \"Startup deadline\" : (~RESET.rising - VDD.cross(V_OK, rising)) <= 16ms\n}\n","power-enable":"chart \"Power enable\" {\n  param trim = 0.5ms\n  param tolerance = [0.9..1.1]\n  param wait_time = trim * tolerance\n  scale { region start : 0ms..6ms width 800px }\n  signal A {\n    0ms : L\n    [1ms..3ms] : H\n  }\n  signal B {\n    0ms : L\n    [2ms..4ms] : H\n  }\n  signal EN {\n    0ms : L\n    after all(A.rising, B.rising) + wait_time : H\n  }\n  rail V (0V..3V) {\n    0ms : 0V\n    0ms : ramp(0V -> 3V, duration=2.7ms)\n  }\n  check \"Guard\" : while (V < 2.7V) assert (EN == L)\n}\n","setup":"chart \"Data setup\" {\n  scale { region bit : 0ns..40ns width 760px }\n  signal CLK {\n    0ns : L\n    25ns : H\n    35ns : L\n  }\n  signal DATA {\n    0ns : L\n    15ns : H\n  }\n  check \"Setup\" : (CLK.rising - DATA.rising) >= 5ns\n}\n","grid-phase":"@mode grid\n@title \"Clock phase  /  50 MHz\"\n@step 10ns\nREF _~_~_~_~_~_~\nCLK45 _~_~_~_~_~_~\nCLK90 _~_~_~_~_~_~\nCLK180 _~_~_~_~_~_~\nDATA X\"IDLE\"==X\"ADDR\"==X\"WRITE\"==X\"ACK\"==\n@phase REF 0\n@phase CLK45 45\n@phase CLK90 90\n@phase CLK180 180\n@arrow REF.rising(3) CLK90.rising(3) \"90°\"\n@dimension REF.rising(1) CLK90.rising(1) \"Δt\"\n","check-ranges":"@mode formal\nchart \"Startup timing\" {\n  scale { region boot : 0ns..100ns width 650px }\n  rail VDD (0V..4V) {\n    threshold GOOD = 2V\n    0ns : 0V\n    at 10ns : ramp(0V -> 3V, duration=30ns)\n  }\n  signal EN {\n    0ns : L\n    45ns : H\n  }\n  signal RESET_N {\n    0ns : L\n    60ns : H\n  }\n  signal SYNC {\n    0ns : L\n    75ns : H\n  }\n  check \"Supply ready\" : EN.rising(1) - VDD.cross(GOOD, rising) >= 10ns\n  check \"Reset delay\" : RESET_N.rising(1) - EN.rising(1) >= 10ns\n}\n","check-bounds":"@mode formal\nchart \"Power good and reset propagation\" {\n  param t_pd = [1.5ns..4.5ns]\n  scale { region power : 0ns..50ns width 800px }\n  signal PG1 {\n    0ns : L\n    5ns : H\n    30ns : L\n  }\n  signal PG2 {\n    0ns : H\n  }\n  signal PG_ALL (delay=t_pd) = PG1 AND PG2\n  check \"min\" : (PG_ALL.rising - PG1.rising) >= 1.5ns\n  check \"max\" : (PG_ALL.rising - PG1.rising) <= 4.5ns\n}\n","wavedrom-setup":"@mode formal\nchart \"Timing Chart\" {\n  scale { region frame : 0ns..35ns width 160px }\n  // WaveDrom cycle = 10ns · t=0 → 5ns · digital only. Check only within the listed windows.\n  // WaveDrom windows [start,end) in ns [{\"id\":\"CLK\",\"startNs\":5,\"endNs\":35},{\"id\":\"D\",\"startNs\":0,\"endNs\":30}]\n  // Initial signal levels may extend left for display. X/Z releases are not recommended as timing references.\n  signal CLK {\n    0ns : L\n    5ns : H\n    10ns : L\n    15ns : H\n    20ns : L\n    25ns : H\n    30ns : L\n  }\n  signal D {\n    0ns : L\n    10ns : H\n  }\n  check \"Setup\" : CLK.rising(2) - D.rising(1) >= 5ns\n}\n// WaveDrom cycle = 10ns · t=0 → 5ns · digital only. Check only within the listed windows.\n// D · Final value held to 35ns\n// Original Grid\n// @mode grid\n// // WaveDrom · drawing only / 作図専用 · 1 cycle ≈ 1ns (illustrative)\n// @step 0.5ns\n// @waveview {\"cycle\":2}\n// CLK ~_~_~_\n// @decorate CLK {\"clockStart\":\"H\",\"sharp\":[0,1,2,3,4,5],\"marks\":[[0,\"up\"],[2,\"up\"],[4,\"up\"]]}\n// D __~~~~\n// @phase D -180 2\n//\n","power-cycle":"chart \"Power cycle\" {\n  rail CORE (0V..1.3V) {\n    0ms : 0V\n    at 1ms : ramp(0V -> 1.1V, duration=1ms)\n    at 10ms : exp(1.1V -> 0V, tau=1ms)\n  }\n  check \"Core ON\" : monotonic(CORE, rising, transition=1)\n  check \"Core OFF\" : monotonic(CORE, falling, transition=2)\n}\n"};
const $=id=>document.getElementById(id);
const {TCL,AppSessionMachine,ExportKind}=window.__TCL_RUNTIME__;
const session=new AppSessionMachine();
session.start();
const editor=$('editor'),sample=$('sample');
const locale=window.__TCL_RUNTIME__.choice();
const japanese=()=>locale.selected;
function label(node,ja,en){
  node.dataset.ja=ja;
  node.dataset.en=en;
  node.textContent=japanese()?ja:en;
}
function language(lang){
  document.querySelectorAll('[data-learn]').forEach(a=>a.href='learn/'+(lang==='ja'?'ja':'en')+'/');
  document.querySelectorAll('[data-topic]').forEach(a=>a.href='learn/'+(lang==='ja'?'ja':'en')+'/'+a.dataset.topic+'.html');
  document.documentElement.lang=locale.set(lang==='ja')?'ja':'en';
  for(const el of document.querySelectorAll('[data-en]')) label(el,el.dataset.ja??el.textContent,el.dataset.en);
  $('lang').textContent=japanese()?'English':'日本語';
  $('lang').lang=japanese()?'en':'ja';
  document.title='Timing-prove · '+(japanese()?'タイミングチャート作成・FPGA 電源シーケンス検証':'Timing diagram editor for FPGA power sequencing');
}
language(new URLSearchParams(location.search).get('lang') || document.documentElement.lang);
$('lang').onclick=()=>language(japanese()?'en':'ja');

// The scope is a pure projection of the slider and the setup example.
function scope(){
  const t=Number($('edge').value),x=84+t*10.4;
  const source=samples.setup.replace('15ns',t+'ns');
  const row=TCL.check(source).drc.results[0];
  $('wave').setAttribute('d','M84 175H'+x+'V137H500');
  $('cursor').setAttribute('d','M'+x+' 29V190');
  $('dimension').setAttribute('d','M'+x+' 98V108M'+x+' 103H344M344 98V108');
  $('band').setAttribute('x',x);
  $('band').setAttribute('width',344-x);
  $('interval').setAttribute('x',(344+x)/2);
  $('interval').textContent=row.worstActualNs+' ns';
  $('ns').textContent=t+' ns';
  $('margin').textContent=(row.marginNs>0?'+':'')+row.marginNs+' ns';
  $('live').textContent=$('live').dataset.status=row.status;
}
$('edge').oninput=scope;
scope();

function clearResult(){
  const img=$('plot').querySelector('img');
  if(img) URL.revokeObjectURL(img.src);
  $('plot').replaceChildren();
  $('result').replaceChildren();
  $('svg').disabled=true;
  $('review').disabled=true;
}
function message(ja,en){
  const p=document.createElement('p');
  label(p,ja,en);
  $('result').append(p);
}
function transition(event){
  if(!event.ok) throw Error(event.code);
}
editor.oninput=()=>{
  clearResult();
  transition(session.send_EDIT());
  message('編集中です。再検証してください。','Edited. Run verification again.');
};
function verify(trigger){
  clearResult();
  const source=editor.value;
  try{
    transition(trigger());
    const a=TCL.analyze(source);
    if(!a.ok && a.stage==='parse') transition(session.send_PARSE_ERR(Math.max(1,a.diagnostics.length)));
    else {
      transition(a.mode==='grid'?session.send_PARSE_OK_GRID():session.send_PARSE_OK_FORMAL());
      transition(a.ok?session.send_SOLVE_OK(a.drc?.violations||0):session.send_SOLVE_ERR());
    }
    if(!a.ok){
      for(const d of a.diagnostics.slice(0,6)){
        const reason=[d.meaning,d.fix].filter(Boolean).join(' ');
        message((d.line||'?')+'行目 · '+reason,'Line '+(d.line||'?')+' · '+reason);
      }
      return;
    }
    if(a.scenarios || a.ir?.pvt || a.ir?.corners?.length){
      message('複数条件はフルエディタで検証してください。','Use the full editor for scenarios, PVT or corners.');
      return;
    }
    visibility.sync(a);
    const svg=TCL.renderAnalysis(a,source,{interactive:false,theme:'Modern',constraints:$('chart-constraints').value,hiddenChecks:visibility.hidden()}).svg;
    const img=new Image();
    img.alt='Timing diagram / タイミング図';
    img.src=URL.createObjectURL(new Blob([svg],{type:'image/svg+xml'}));
    $('plot').append(img);
    const rows=a.drc?.results||[];
    if(!rows.length) message('作図のみ。検証条件がありません。','Diagram only. No checks.');
    for(const row of rows){
      const line=document.createElement('div'),status=document.createElement('span'),name=document.createElement('strong'),detail=document.createElement('span');
      line.className='check';
      status.className='badge';
      status.textContent=status.dataset.status=row.status;
      name.textContent=row.name;
      if(row.status==='UNKNOWN') detail.textContent=row.message||'—';
      else label(detail,'余裕 '+(row.marginText??'—'),'Margin '+(row.marginText??'—'));
      line.append(status,name,detail);
      $('result').append(line);
    }
    $('svg').disabled=!session.v.canExport;
    $('review').disabled=!session.v.canExport||!rows.length;
  }catch(e){
    clearResult();
    message('検証できませんでした。'+e.message,'Could not verify. '+e.message);
  }
}
function load(first){
  $('chart-constraints').value='all';
  visibility.sync(null,true);
  editor.value=samples[sample.value];
  $('file').textContent=sample.value+'.tpp';
  verify(()=>first?session.send_BOOT_PARSE():session.send_LOAD_TEMPLATE());
}
function run(){ verify(()=>session.send_EDIT()); }
sample.onchange=()=>load(false);
$('reset').onclick=()=>load(false);
const visibility=window.__TCL_RUNTIME__.checkVisibility($('constraint-pick'),run);
$('run').onclick=run;
$('chart-constraints').onchange=run;
editor.onkeydown=e=>{
  if((e.metaKey||e.ctrlKey)&&e.key==='Enter'){ e.preventDefault();run(); }
};
function download(url,filename){
  const a=document.createElement('a');
  a.href=url;a.download=filename;a.click();
}
$('save').onclick=()=>{
  download('data:text/plain;charset=utf-8,'+encodeURIComponent(editor.value),$('file').textContent);
};
$('svg').onclick=()=>{
  const img=$('plot').querySelector('img');
  if(!img||!session.send_EXPORT_START(ExportKind.Svg).ok) return;
  try{download(img.src,sample.value+'.svg');session.send_EXPORT_DONE();}
  catch(e){session.send_EXPORT_FAIL();message('保存に失敗しました。','Download failed.');}
};
$('review').onclick=()=>{
  if(!session.send_EXPORT_START(ExportKind.Markdown).ok)return;
  try{
    const report=TCL.margin(editor.value);
    if(!report.markdown)throw Error('No report');
    download('data:text/markdown;charset=utf-8,'+encodeURIComponent(report.markdown),sample.value+'-review.md');
    session.send_EXPORT_DONE();
  }catch(e){
    session.send_EXPORT_FAIL();
    message('審査資料を保存できませんでした。','Review export failed.');
  }
};
// Only preselect examples shipped with this page.
const requestedSample=new URLSearchParams(location.search).get('sample');
if(Object.hasOwn(samples,requestedSample)) sample.value=requestedSample;
load(true);

// The preview is an image. Route actions through the same controls as the toolbar.
{
  const preview=$('plot'),scopeChart=$('wave').closest('svg');
  for(const node of [preview,scopeChart]){
    node.dataset.waveLine='preview';
    node.tabIndex=0;
    node.setAttribute('aria-haspopup','menu');
    node.addEventListener('contextmenu',e=>{if(e.shiftKey)e.stopPropagation();});
  }
  window.__TCL_RUNTIME__.installWaveMenu({
    host:$('top'),
    resolve(node){
      const ja=japanese();
      const items=node===scopeChart
        ? [['edge',ja?'DATA の立上りを調整':'Adjust DATA rising edge']]
        : [['editor',ja?'DSL を編集':'Edit DSL'],['run',ja?'検証する':'Verify'],
           ['svg',ja?'SVG を保存':'Save SVG'],['save',ja?'.tpp を保存':'Save .tpp']];
      return {source:editor.value,title:ja?'タイミング図':'Timing diagram',items:items.filter(([id])=>!$(id).disabled)};
    },
    perform(_,id){
      if(id==='editor'||id==='edge')$(id).focus();
      else $(id).click();
    }
  });
}
