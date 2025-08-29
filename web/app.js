const BASE = location.origin; // assumes same host/port as server
const $ = (id) => document.getElementById(id);

async function getVersion(){
  try {
    const r = await fetch(`${BASE}/version`);
    const j = await r.json();
    $('ver').textContent = `Server version: ${j.version}`;
  } catch(e){ $('ver').textContent = 'Server not reachable.'; }
}

$('runAstar').onclick = async () => {
  const payload = {
    map: $('mapText').value,
    start: [parseInt($('startQ').value||0), parseInt($('startR').value||0)],
    goal:  [parseInt($('goalQ').value||0), parseInt($('goalR').value||0)]
  };
  const r = await fetch(`${BASE}/astar`, { method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify(payload) });
  $('astarOut').textContent = await r.text();
};

$('runCbs').onclick = async () => {
  const payload = {
    map: $('mapText').value,
    agents: JSON.parse($('agentsJson').value || '{"agents":[]}'),
    allow_wait: $('allowWait').checked,
    hold_goals: $('holdGoals').checked,
    objective: $('objective').value,
    heuristic: $('heuristic').value,
    max_nodes: parseInt($('maxNodes').value||10000),
    ecbs_w: parseFloat($('ecbsW').value||1.0)
  };
  const r = await fetch(`${BASE}/cbs`, { method:'POST', headers:{'Content-Type':'application/json'}, body: JSON.stringify(payload) });
  $('cbsOut').textContent = await r.text();
};

getVersion();


// Visualizer
(function(){
  const cv = document.getElementById('viz'); if(!cv) return;
  const ctx = cv.getContext('2d');
  let anim=null, t=0, speed=1.0, paths=[];

  document.getElementById('play').onclick = ()=>{ if(anim) return; anim = requestAnimationFrame(loop); };
  document.getElementById('pause').onclick = ()=>{ if(anim) cancelAnimationFrame(anim), anim=null; };
  document.getElementById('speed').oninput = (e)=>{ speed = parseFloat(e.target.value||1); };

  function draw(){
    ctx.clearRect(0,0,cv.width,cv.height);
    ctx.fillStyle = '#eee'; ctx.fillRect(0,0,cv.width,cv.height);
    const scale = 20, ox = cv.width/2, oy = cv.height/2;
    // draw agents at time t (rounded)
    const tt = Math.floor(t);
    for (let p=0;p<paths.length;p++){
      const steps = paths[p];
      if (!steps || steps.length==0) continue;
      let st = steps[0];
      for (let k=0;k<steps.length;k++){ if (steps[k].t<=tt) st = steps[k]; else break; }
      const x = ox + scale*(st.q + st.r/2), y = oy + scale*(Math.sqrt(3)/2*st.r);
      ctx.beginPath(); ctx.arc(x,y,6,0,Math.PI*2); ctx.fillStyle = '#000'; ctx.fill();
    }
  }
  function loop(ts){
    t += 0.05 * speed;
    draw();
    anim = requestAnimationFrame(loop);
  }

  // Hook CBS output to the viewer
  const oldRun = $('runCbs').onclick;
  $('runCbs').onclick = async () => {
    await oldRun();
    try {
      const out = JSON.parse($('cbsOut').textContent);
      paths = (out.paths||[]).map(p => p.steps);
      t = 0; draw();
    } catch(e){ /* ignore */ }
  };
})();
