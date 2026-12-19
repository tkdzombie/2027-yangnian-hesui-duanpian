/* 春铃 / 回望
 * Viewer for a single vertex buffer. The three legible images are the
 * silhouettes of one fixed installation, seen through different lenses.
 */
(() => {
'use strict';
const $ = id => document.getElementById(id);
const data = JSON.parse($('content').textContent);
$('content').remove();
const decode = text => {
  const str=atob(text), arr=new Uint8Array(str.length);
  for(let i=0;i<arr.length;i++) arr[i]=str.charCodeAt(i);
  return new Float32Array(arr.buffer);
};
const film=decode(data.cards), eyes=decode(data.optics), n=film.length/10;
const TAU=2*Math.PI, mix=(a,b,r)=>a+r*(b-a), clamp=(x,a=0,b=1)=>Math.min(b,Math.max(a,x));
function ease(x){ x=clamp(x); return x*x*x*(10+x*(-15+6*x)); }
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches;
const stops=Array.from(document.querySelectorAll('[data-view]'));
const art=$('art'), bg=$('night').getContext('2d'), spark=$('light').getContext('2d'), album=new Image();
const state={a:0,tilt:0,zoom:1,dx:0,dy:0};
let W=0,H=0,dpr=1,cx=0,cy=0,unit=1,space=1,cam,renderer=null,dirty=true,ready=false,pulses=0;
let motion=null,tour=false,audio=null,speaker=null,muted=true,shot=0,hot=-1,hover=null;
let pointer=new Map(), pinch=null,drag=null,lastKey=-1,lastStop=-1,nowPlaying=false;
const update=()=>{dirty=true};
const dot=(v,w)=>v[0]*w[0]+v[1]*w[1]+v[2]*w[2];
const blend=(v,w,t)=>v.map((a,i)=>mix(a,w[i],t));
const dotAt=(j,v)=>film[j]*v[0]+film[j+1]*v[1]+film[j+2]*v[2];
function quat(m){
  const a=m[0],b=m[3],c=m[6],d=m[1],e=m[4],f=m[7],g=m[2],h=m[5],i=m[8];
  const tr=a+e+i;
  let q;
  if(tr>0)q=[h-f,c-g,d-b,1+tr];
  else if(a>e&&a>i)q=[1+a-e-i,b+d,c+g,h-f];
  else if(e>i)q=[b+d,1-a+e-i,f+h,c-g];
  else q=[c+g,f+h,1-a-e+i,d-b];
  const length=Math.hypot(...q);
  return q.map(k=>k/length);
}
function slerp(q,r,t){
  let d=clamp(dot(q,r)+q[3]*r[3],-1,1);
  if(d<0){r=r.map(v=>-v);d=-d}
  if(d>.9999)return blend(q,r,t);
  const a=Math.acos(d),x=Math.sin((1-t)*a)/Math.sin(a),y=Math.sin(t*a)/Math.sin(a);
  return q.map((v,i)=>x*v+y*r[i]);
}
const cameras=[0,1,2].map(i=>quat(eyes.subarray(i*12)));
function camera(){
  const {a,tilt,zoom,dx,dy}=state;
  const id=Math.min(1,Math.floor(a)),t=a-id,j=id*12;
  const [x,y,z,w]=slerp(cameras[id],cameras[id+1],t);
  const r=[1-2*(y*y+z*z),2*(x*y+z*w),2*(z*x-y*w)];
  const uy=[2*(x*y-z*w),1-2*(x*x+z*z),2*(y*z+x*w)];
  const fw=[2*(z*x+y*w),2*(y*z-x*w),1-2*(x*x+y*y)];
  const u=uy.map((k,i)=>k*Math.cos(tilt)+fw[i]*Math.sin(tilt));
  const f=fw.map((k,i)=>k*Math.cos(tilt)-uy[i]*Math.sin(tilt));
  const offX=mix(eyes[j+9],eyes[j+21],t),offY=mix(eyes[j+10],eyes[j+22],t);
  const soft=Math.sin(t*Math.PI)**2;
  const dist=eyes[11]-soft*(id===0?3.82:4.237);
  const hs=[6.25,6.7,4.02],ws=[5.71,6.15,8.15];
  const height=mix(hs[id],hs[id+1],t)+soft*(id?2.22:1.56);
  const width=mix(ws[id],ws[id+1],t)+soft*1.25;
  const span=W/H<.9?.846:.772;
  const size=Math.min(space/height,W*span/width);
  const scale=size*zoom,sx=cx+dx,sy=cy+dy;
  const axisX=sx-scale*offX,axisY=sy+scale*offY;
  return {r,u,f,offX,offY,axisX,axisY,dist,scale,sx,sy,size,
    project(p){const k=scale*dist/(dist-dot(f,p));return [axisX+k*dot(p,r),axisY-k*dot(p,u)]}};
}
// Four corners per photograph. Everything below this upload, including a
// change of station, alters the *camera* only.
function hardware(gl){
  function shader(kind,source){
    const obj=gl.createShader(kind);
    gl.shaderSource(obj,source);
    gl.compileShader(obj);
    if(!gl.getShaderParameter(obj,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(obj));
    return obj;
  }
  const prog=gl.createProgram();
  gl.attachShader(prog,shader(gl.VERTEX_SHADER,[
    'attribute vec3 coord;',
    'attribute vec4 item;',
    'attribute vec3 norm;',
    'uniform vec3 right, up, front;',
    'uniform vec2 shift, units;',
    'uniform float radius;',
    'varying vec2 tex, uv;',
    'varying vec4 brass;',
    'varying float mainCard;',
    'void main(){',
    ' float d=radius-dot(coord,front);',
    ' vec2 xy=vec2(dot(coord,right),dot(coord,up));',
    ' gl_Position=vec4(units*radius*xy+shift*d,1.5*d-20.0,d);',
    ' uv=item.xy; mainCard=step(347.5,item.z);',
    ' vec2 origin=vec2(mod(item.z,20.0),floor(item.z*.05+.0001))*vec2(100.,58.);',
    ' tex=(origin+2.+uv*vec2(96.,54.))/vec2(2000.,1044.);',
    ' float warm=abs(dot(norm,normalize(front-.47*right+.39*up)));',
    ' brass=vec4(item.w,warm,abs(dot(norm,front)),(radius-d)/6.5);',
    '}'
  ].join('\n')));
  gl.attachShader(prog,shader(gl.FRAGMENT_SHADER,[
    'precision highp float;',
    'varying vec2 tex, uv;',
    'varying vec4 brass;',
    'varying float mainCard;',
    'uniform sampler2D atlas;',
    'uniform sampler2D closePrint;',
    'uniform float closeup;',
    'void main(){',
    ' vec3 rgb=mainCard>.5?texture2D(closePrint,uv).rgb:texture2D(atlas,tex).rgb;',
    ' vec2 margin=min(uv,1.-uv)*vec2(1.,.5625);',
    ' float edge=min(margin.x,margin.y);',
    ' float line=1.-smoothstep(.014,.024+.034*(1.-closeup),edge);',
    ' float y=dot(rgb,vec3(.28,.60,.12));',
    ' float a=brass.x;',
    ' float metal=brass.y;',
    ' float z=brass.w;',
    ' float flash=pow(metal,23.);',
    ' vec3 cream=vec3(1.,.731,.412)*(.44+.55*y+.19*metal+.087*z)+vec3(.19,.174,.174)*a;',
    ' vec3 art=mix(cream,rgb,.264+.736*closeup);',
    ' art*=mix(.85+.135*brass.z+.09*z+.103*a,1.,closeup);',
    ' vec3 rim=vec3(1.15,.698,.29)*(.77+.26*a+.25*metal)+.23*vec3(1.,1.,.77)*metal;',
    ' art=mix(art,rim,line);',
    ' art+=vec3(1.,.86,.651)*flash*(.26-.12*closeup);',
    ' gl_FragColor=vec4(art,1.);',
    '}'
  ].join('\n')));
  gl.linkProgram(prog);
  if(!gl.getProgramParameter(prog,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(prog));
  gl.useProgram(prog);
  const vertices=new Float32Array(4*n*10),tri=new Uint16Array(6*n);
  for(let i=0;i<n;i++){
    const p=i*10, a=p+3,b=p+6;
    const nx=film[b+1]*film[a+2]-film[b+2]*film[a+1];
    const ny=film[b+2]*film[a]-film[b]*film[a+2];
    const nz=film[b]*film[a+1]-film[b+1]*film[a];
    const l=Math.hypot(nx,ny,nz);
    for(let k=0;k<4;k++){
      const x=k%2,y=k>>1,o=(i*4+k)*10;
      for(let j=0;j<3;j++) vertices[o+j]=film[p+j]+(x-.5)*film[a+j]+(y-.5)*film[b+j];
      vertices.set([x,y,film[p+9],(i*53%151)/151,nx/l,ny/l,nz/l],o+3);
    }
    const j=i*4;
    tri.set([j,j+1,j+2,j+2,j+1,j+3],i*6);
  }
  gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
  gl.bufferData(gl.ARRAY_BUFFER,vertices,gl.STATIC_DRAW);
  gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());
  gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,tri,gl.STATIC_DRAW);
  for(const [name,count,offset] of [['coord',3,0],['item',4,12],['norm',3,28]]){
    const p=gl.getAttribLocation(prog,name);
    gl.enableVertexAttribArray(p);
    gl.vertexAttribPointer(p,count,gl.FLOAT,false,40,offset);
  }
  const u={};
  for(const key of ['shift','units','right','up','front','radius','closeup','atlas'])u[key]=gl.getUniformLocation(prog,key);
  gl.activeTexture(gl.TEXTURE0);
  gl.bindTexture(gl.TEXTURE_2D,gl.createTexture());
  gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,album);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.LINEAR);
  gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
  for(const k of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(gl.TEXTURE_2D,k,gl.CLAMP_TO_EDGE);
  gl.uniform1i(u.atlas,0);
  gl.activeTexture(gl.TEXTURE1);
  gl.bindTexture(gl.TEXTURE_2D,gl.createTexture());
  gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,first);
  for(const k of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(gl.TEXTURE_2D,k,gl.CLAMP_TO_EDGE);
  for(const k of [gl.TEXTURE_MIN_FILTER,gl.TEXTURE_MAG_FILTER])gl.texParameteri(gl.TEXTURE_2D,k,gl.LINEAR);
  gl.uniform1i(gl.getUniformLocation(prog,'closePrint'),1);
  gl.enable(gl.DEPTH_TEST);
  gl.clearColor(0,0,0,0);
  return c=>{
    gl.viewport(0,0,art.width,art.height);
    gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    gl.uniform3fv(u.right,c.r);gl.uniform3fv(u.up,c.u);gl.uniform3fv(u.front,c.f);
    gl.uniform2f(u.shift,2*c.axisX/W-1,1-2*c.axisY/H);
    gl.uniform2f(u.units,2*c.scale/W,2*c.scale/H);
    gl.uniform1f(u.radius,c.dist);
    gl.uniform1f(u.closeup,clamp((state.zoom-1)*.18));
    gl.drawElements(gl.TRIANGLES,tri.length,gl.UNSIGNED_SHORT,0);
  };
}

// A painter's-order fallback for browsers with 3D disabled. We also
// reuse this local projection for hit testing each individual print.
const X=new Float32Array(n),Y=new Float32Array(n),Z=new Float32Array(n);
const ax=new Float32Array(n),ay=new Float32Array(n),bx=new Float32Array(n),by=new Float32Array(n);
function project(c){
  const {r,u,f,scale,dist,axisX,axisY}=c;
  for(let i=0;i<n;i++){
    const j=i*10;
    const z=dotAt(j,f),d=dist-z,m=scale*dist/d;
    Z[i]=z;
    const x=dotAt(j,r),y=dotAt(j,u),da=dotAt(j+3,f)/d,db=dotAt(j+6,f)/d;
    X[i]=axisX+x*m;Y[i]=axisY-y*m;
    ax[i]=m*(dotAt(j+3,r)+x*da);ay[i]=-m*(dotAt(j+3,u)+y*da);
    bx[i]=m*(dotAt(j+6,r)+x*db);by[i]=-m*(dotAt(j+6,u)+y*db);
  }
}
function pick(x,y,threshold){
  let idx=-1,score=1e9;
  for(let i=0;i<n;i++){
    const dx=x-X[i],dy=y-Y[i],t=ax[i]*by[i]-ay[i]*bx[i];
    const inside=Math.abs(t)>.2&&Math.abs(dx*by[i]-dy*bx[i])<.5*Math.abs(t)&&Math.abs(dy*ax[i]-dx*ay[i])<.5*Math.abs(t);
    const sep=dx*dx+dy*dy;
    if(!inside&&sep>threshold*threshold)continue;
    const cost=inside?-50-Z[i]:sep-Z[i]*.15;
    if(cost<score){score=cost;idx=i}
  }
  return idx;
}
function canvasMode(context){
  const order=Array.from({length:n},(_,i)=>i);
  const sheet=document.createElement('canvas');
  sheet.width=album.width;sheet.height=album.height;
  const ink=sheet.getContext('2d');
  ink.drawImage(album,0,0);
  ink.fillStyle='#ffc4729f';ink.fillRect(0,0,sheet.width,sheet.height);
  ink.globalCompositeOperation='screen';ink.fillStyle='#e398535a';ink.fillRect(0,0,sheet.width,sheet.height);
  const colors=['#f5a947','#ee9641','#ffe4a7','#ffd06b','#ffcb8c','#d68029'];
  return c=>{
    const h=context;
    h.setTransform(1,0,0,1,0,0);h.clearRect(0,0,art.width,art.height);
    order.sort((i,j)=>Z[i]-Z[j]);
    for(let i of order){
      if(Math.abs(X[i]-W*.5)>W*.5+c.scale*.31||Math.abs(Y[i]-H*.5)>H*.5+c.scale*.18)continue;
      const id=film[i*10+9];
      h.setTransform(dpr*ax[i],dpr*ay[i],dpr*bx[i],dpr*by[i],dpr*X[i],dpr*Y[i]);
      h.fillStyle=colors[i%6];
      h.fillRect(-.53,-.55,1.06,1.1);
      if(id===348 && state.zoom>2)h.drawImage(first,-.49,-.475,.98,.95);
      else h.drawImage(state.zoom>=3?album:sheet,id%20*100+2,Math.floor(id/20)*58+2,96,54,-.49,-.475,.98,.95);
    }
    h.setTransform(1,0,0,1,0,0);
  };
}

let seed=2027;
const rand=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296);
const points=Array.from({length:1360},()=>[rand(),rand(),rand(),rand()]);
const gleams=Array.from({length:57},()=>[Math.floor(rand()*n),rand()*Math.PI,rand(),rand()]);
function haze(ctx,x,y,size,bg,edge){
  const g=ctx.createRadialGradient(x,y,0,x,y,size);
  g.addColorStop(0,bg);g.addColorStop(1,edge||'rgba(0,0,0,0)');
  ctx.fillStyle=g;ctx.fillRect(x-size,y-size,2*size,2*size);
}
function star(ctx,x,y,size,color){
  ctx.fillStyle=color;ctx.beginPath();
  ctx.moveTo(x-size,y);ctx.quadraticCurveTo(x,y,x,y-1.42*size);
  ctx.quadraticCurveTo(x,y,x+size,y);ctx.quadraticCurveTo(x,y,x,y+1.42*size);
  ctx.quadraticCurveTo(x,y,x-size,y);ctx.fill();
}
function dial(c){
  const g=bg,s=Math.min(W,H);
  g.setTransform(dpr,0,0,dpr,0,0);
  g.fillStyle='#040914';g.fillRect(0,0,W,H);
  const dx=clamp(c.sx,cx-.4*W,cx+.4*W),dy=clamp(c.sy,cy-.4*H,cy+.4*H);
  haze(g,dx,dy,Math.max(W*.69,H*.75),'#1a3043','#060d1940');
  haze(g,cx-.42*s*Math.cos(state.a*3.7),cy+.26*s,.85*s,'#16496d4d','#08061200');
  haze(g,cx+.53*s*Math.cos(state.a*2.69),cy-.25*s,.7*s,'#58314939','#19122800');
  g.globalCompositeOperation='lighter';
  for(const [x,y,k,l] of points){
    const px=(x*W+state.a*(l-.5)*s*.38+W)%W;
    const py=(y*H+state.tilt*H*(l-.5)+H)%H;
    const r=(.33+1.3*k**5)*clamp(W/1400,.69,1.31);
    g.globalAlpha=.18+.57*k;
    g.fillStyle=l>.37?'#a5d4ff':'#ffc374';
    g.fillRect(px,py,r,r);
    if(k>.96){haze(g,px,py,r*6,l>.62?'#4d7ba862':'#eda35456');star(g,px,py,r*1.45,'#ffe9baae')}
  }
  g.globalCompositeOperation='source-over';
  g.globalAlpha=1;
  const R=Math.min(Math.min(W*.507,H*.43),.616*space)*Math.pow(state.zoom,.33)*(1+.051*state.a);
  g.save();g.translate(mix(cx,c.sx,.18),mix(cy,c.sy,.18));
  g.rotate(.107-state.a*1.12);
  g.scale(1,1-.192*Math.sin(Math.PI*state.a)**2-.18*Math.abs(state.tilt));
  const ring=(r,opacity,col='#f2ac62',width=.82)=>{
    g.globalAlpha=opacity;g.beginPath();g.arc(0,0,r*R,0,TAU);g.strokeStyle=col;g.lineWidth=width;g.stroke();
  };
  ring(.982,.153);ring(.994,.29);ring(1,.35);ring(1.051,.29);ring(1.06,.24);ring(1.16,.153);
  ring(1.218,.18,'#9bbccf');ring(1.237,.107,'#b7ddf7');ring(1.51,.105);ring(1.515,.113);
  for(let i=0;i<240;i++){
    const large=i%20===0,medium=i%5===0;
    g.globalAlpha=large?.92:medium?.55:.35;
    g.strokeStyle=large?'#f5a756':'#e29b56';g.lineWidth=large?1.35:.75;
    g.beginPath();g.moveTo(0,-R);g.lineTo(0,-R*(large?1.066:medium?1.042:1.024));g.stroke();
    if(large){
      const y=R*1.112;
      haze(g,0,-y,R*.089,'rgba(249,136,53,.26)');
      g.lineWidth=.74;g.strokeStyle='#d98f55';g.beginPath();g.arc(0,-y,R*.016,0,TAU);g.stroke();
      star(g,0,-y,R*.011,'#ffd389');
      g.beginPath();g.moveTo(0,-1.131*R);g.lineTo(0,-1.213*R);g.strokeStyle='#c08d547b';g.stroke();
    }
    if(medium){g.beginPath();g.arc(0,-R*1.201,large?1.62:1,0,TAU);g.fillStyle='#efac75';g.fill()}
    g.rotate(TAU/240);
  }
  g.restore();
  g.globalAlpha=1;
}
function lighting(c,sec){
  const g=spark;
  g.setTransform(dpr,0,0,dpr,0,0);
  g.clearRect(0,0,W,H);
  g.globalCompositeOperation='lighter';
  for(const [i,phase,f,s] of gleams){
    const glow=Math.pow(.5+.5*Math.cos(sec*(.9+1.9*f)+phase*2),12);
    if(glow<.02||X[i]<0||X[i]>W||Y[i]<0||Y[i]>H)continue;
    const size=glow*clamp(c.scale*.144,6,17)*(.78+.44*s);
    g.globalAlpha=.84*glow;
    haze(g,X[i],Y[i],size*2.17,'#ffb047a2');
    star(g,X[i],Y[i],size,'#ffe9b8');
    g.fillStyle='#ffd9ab85';g.fillRect(X[i]-size*1.9,Y[i]-.37,size*3.8,.74);
  }
  if(pulses>0){
    g.globalAlpha=clamp(pulses*pulses*.35);
    haze(g,c.sx,c.sy,c.size*4.7,'#ffbc65a4');
  }
  g.globalAlpha=1;
  g.globalCompositeOperation='source-over';
}

// The pitches of the countdown are played backwards as the roll is repaired.
function strike(key,vol=.22,wait=0,tail=2.65){
  if(!audio||muted||document.hidden)return;
  const at=audio.currentTime+wait;
  const pitch=440*Math.pow(2,(key-69)/12);
  for(const [ratio,v,d] of [[1,.61,1],[1.002,.25,1.41],[2.012,.29,.51],[3.752,.149,.32],[5.124,.051,.13]]){
    const o=audio.createOscillator(),g=audio.createGain();
    o.frequency.setValueAtTime(ratio*pitch,at);
    o.frequency.exponentialRampToValueAtTime(ratio*pitch*.999,at+tail*d);
    g.gain.setValueAtTime(.0001,at);
    g.gain.exponentialRampToValueAtTime(v*vol,at+.013);
    g.gain.exponentialRampToValueAtTime(.0001,at+d*tail);
    o.connect(g);g.connect(speaker);o.start(at);o.stop(at+tail*d+.01);
    o.onended=()=>{o.disconnect();g.disconnect()};
  }
}
function chord(i){
  const key=[62,66,69][i];
  strike(key,.191);strike(key+12,.12,.127);strike(key-12,.142,.059,3.5);
}
function toggleSound(){
  if(!audio){
    const AC=window.AudioContext||window.webkitAudioContext;
    if(!AC)return;
    audio=new AC();speaker=audio.createGain();speaker.gain.value=0;
    const limiter=audio.createDynamicsCompressor();
    speaker.connect(limiter);limiter.connect(audio.destination);
  }
  audio.resume().catch(()=>{});
  muted=!muted;
  speaker.gain.setTargetAtTime(muted?0:.76,audio.currentTime,.019);
  soundMenu();
  if(!muted&&!dialog.open)chord(Math.round(state.a));
}
const dialog=$('detail');
// The one-second films are ordinary local MP4s. Each pair of neighbours
// shares fifteen frames. Assemble a single small Blob for the open print
// only. It ends on its own without timers or a network request.
const stock=$('motionStock'), gate=$('gate'), replay=$('borrow'), saveFilm=$('keepsake');
let packets=null,strip=null,rollURL=null,canProject=!!stock.textContent.length;
// Keep one decoder. Paging through contact prints never starts a decoder,
// and the viewer never loads an entire movie into an HTML media element.
const projector=document.createElement('video');
projector.preload='none';projector.playsInline=true;
projector.setAttribute('aria-hidden','true');
projector.setAttribute('playsinline','');
projector.disablePictureInPicture=true;
gate.appendChild(projector);
const printSound=$('printSound');
printSound.appendChild($('sound').firstElementChild.cloneNode(true));
printSound.onclick=toggleSound;
function soundMenu(){
  for(const btn of [$('sound'),printSound]){
    btn.setAttribute('aria-pressed',!muted);
    btn.title=muted?'开启声音':'关闭声音';btn.setAttribute('aria-label',btn.title);
  }
  if(strip)strip.muted=muted;
}
function windDown(){
  dialog.classList.remove('running');
  replay.setAttribute('aria-pressed','false');
  replay.title='播放这一秒';
}
function releasePrint(){
  windDown();
  if(strip){
    const old=strip;strip=null;
    old.onplaying=old.onended=old.onerror=old.onpause=null;
    old.pause();old.muted=true;old.classList.remove('lit');
  }
  if(rollURL){
    if(projector.src!==rollURL)URL.revokeObjectURL(rollURL);
    rollURL=null;
  }
  saveFilm.removeAttribute('href');
  saveFilm.hidden=printSound.hidden=replay.hidden=true;
  dialog.classList.remove('live');
  gate.classList.remove('active');
}
function makePrint(i,end){
  if(!canProject)return;
  try{
    if(!packets){packets=JSON.parse(stock.textContent);stock.remove();stock.textContent=''}
    const pieces=packets.records[i].map(piece=>{
      const s=typeof piece==='number'?packets.pool[piece]:piece;
      if(Uint8Array.fromBase64)return Uint8Array.fromBase64(s);
      const data=atob(s),part=new Uint8Array(data.length);
      for(let j=0;j<data.length;j++)part[j]=data.charCodeAt(j);
      return part;
    });
    rollURL=URL.createObjectURL(new Blob(pieces,{type:'video/mp4'}));
    saveFilm.href=rollURL;
    saveFilm.download=$('save').download.replace('.jpg','_一秒.mp4');
    saveFilm.hidden=false;
    dialog.classList.add('live');
    $('save').textContent=end?'存贺卡':'存照片';
    const v=projector,url=rollURL;
    if(!v.canPlayType('video/mp4'))return;
    strip=v;v.muted=muted;
    v.onplaying=()=>{
      if(strip!==v||v.currentSrc!==url||v.paused)return;
      v.classList.add('lit');dialog.classList.add('running');
      replay.setAttribute('aria-pressed','true');
      replay.title='回到照片';
      const tick=()=>{
        if(strip!==v||v.currentSrc!==url||v.paused)return;
        replay.style.setProperty('--elapsed',(v.currentTime*360)+'deg');
        if(!reduced)requestAnimationFrame(tick);
      };
      tick();
    };
    v.onended=v.onpause=()=>{if(v===strip&&v.paused)windDown()};
    v.onerror=()=>{
      if(v!==strip||v.src!==url)return;
      windDown();replay.hidden=printSound.hidden=true;
      gate.classList.remove('active');
    };
    replay.querySelector('span').textContent=end?'小羊拜年':'还它一秒';
    replay.hidden=false;printSound.hidden=$('sound').hidden;
    gate.classList.add('active');
  }catch(e){releasePrint();canProject=false}
}
function projectSecond(){
  const clip=strip;
  if(!clip||replay.hidden)return;
  if(!clip.paused){clip.pause();return}
  const url=rollURL;
  if(clip.src!==url){
    // A decoder may still be draining the previous frame after pause().
    // Change the source only when projecting, and retire its URL afterwards.
    const previous=clip.src;
    clip.src=url;
    if(previous)setTimeout(()=>URL.revokeObjectURL(previous),2000);
  }
  else if(clip.readyState>0)clip.currentTime=0;
  clip.muted=muted;
  clip.play().catch(()=>{
    if(clip===strip&&clip.src===url)windDown();
  });
}
replay.onclick=projectSecond;
document.addEventListener('visibilitychange',()=>{if(document.hidden&&strip)strip.pause()});
function fill(idx){
  releasePrint();
  const end=idx===349;
  shot=idx;
  const t=idx===348?218.04:end?297.37:.5*(idx+.491);
  let frame=Math.round(t*60);
  const pair=n=>('0'+Math.floor(n)).slice(-2);
  const stamp=[pair(frame/3600),pair((frame/60)%60),pair(frame%60)].join(':');
  const name=data.chapters.filter(([s])=>s<=t).slice(-1)[0][1];
  $('serial').textContent=end?'丁未羊年':'№ '+String(idx+1).padStart(3,'0');
  $('time').textContent=end?'2027':stamp;
  $('time').title=end?'':'分、秒、帧（60 帧/秒）';
  $('caption').textContent=end?'找回的那一秒':name;
  $('still').src=end?data.gift:data.shots[idx];$('still').alt=end?'春铃的羊年贺卡':name+'，第'+(idx+1)+'幅画面';
  $('save').href=$('still').src;
  $('save').download=end?'春铃_2027_新春贺卡.jpg':'春铃_'+name+'_'+stamp.replaceAll(':','-')+'.jpg';
  $('save').textContent=end?'收下贺卡':'保存画格';
  dialog.classList.toggle('end',end);dialog.classList.toggle('wide',idx>=348);
  makePrint(idx,end);
  if(end){
    [62,66,69,74,78,81,86].forEach((k,i)=>strike(k,i>2?.109:.17,i*.147,3.4));
  }else strike([74,76,78,81,83][idx%5],.075,0,1.27);
}
function open(idx){
  abortTour();hover=null;highlight(-1);fill(idx);
  if(!dialog.open)dialog.showModal();
}
function step(d){if(shot!==349)fill((shot+d+349)%349)}
$('dismiss').onclick=()=>dialog.close();
$('prev').onclick=()=>step(-1);
$('after').onclick=()=>step(1);
$('gift').onclick=()=>open(349);
dialog.onclick=e=>{if(e.target===dialog)dialog.close()};
let startStill=0,startY=0;
$('still').onpointerdown=e=>{
  startStill=e.clientX;startY=e.clientY;
  $('still').setPointerCapture(e.pointerId);
};
$('still').onpointerup=e=>{
  if(Math.abs(e.clientX-startStill)>39)step(e.clientX<startStill?1:-1);
  else if(Math.hypot(e.clientX-startStill,e.clientY-startY)<8&&e.button===0)projectSecond();
};
dialog.onclose=()=>{releasePrint();update();art.focus({preventScroll:true})};
function highlight(i){
  hot=i;
  const box=$('focus');
  box.hidden=i<0;art.style.cursor=i>=0?'pointer':drag?'grabbing':'grab';
  if(i<0)return;
  const size=clamp(Math.hypot(ax[i],ay[i]),17,57)+9;
  box.style.cssText='left:'+X[i]+'px;top:'+Y[i]+'px;width:'+size+'px;height:'+size+'px';
}
function marker(c){
  const a=state.a,near=Math.round(a),level=Math.abs(a-near)<.001&&Math.abs(state.tilt)<.001;
  const stop=level?near:-1;
  $('needle').style.left=(a*50)+'%';
  if(stop!==lastStop){
    stops.forEach((b,i)=>b.setAttribute('aria-current',i===stop));
    if(stop!==-1){
      if(lastKey!==stop&&!reduced){pulses=1;chord(stop)}
      lastKey=stop;
    }
    lastStop=stop;
  }
  const lamp=$('gift'),[gx,gy]=c.project(eyes.subarray(36));
  const show=stop===2&&gx>15&&gx<W-15&&gy>27&&gy<H-64;
  lamp.hidden=!show;
  if(show){
    lamp.style.left=gx+'px';lamp.style.top=gy+'px';
    lamp.style.setProperty('--size',clamp(.294*c.scale,13,42)+'px');
  }
  document.body.classList.toggle('close',state.zoom>1.18);
  const help=show?'点亮零里的小钟':tour?'同一组画格 · 三个视角':
    state.zoom>1.2?'拖动平移 · 点开一格':
    level?'左右拖动 · 点开一格':'转动视角 · 轻点下方刻度归位';
  if($('clue').textContent!==help)$('clue').textContent=help;
}
function setTour(b){
  tour=b;
  $('tour').setAttribute('aria-pressed',b);
  $('tour').querySelector('span').textContent=b?'暂停转动':'自动转动';
  update();
}
function abortTour(){
  motion=null;if(tour)setTour(false);
}
function animate(target,ms,done=null,wait=0){
  motion={source:{...state},target,start:performance.now()+wait,ms,done};
  highlight(-1);hover=null;update();
}
function setStation(i,duration,done=null,wait=0){
  const target={a:clamp(i,0,2),tilt:0,zoom:1,dx:0,dy:0};
  const delta=Math.abs(target.a-state.a);
  const ms=duration??(delta<.018?530:1160+delta*1050);
  animate(target,reduced&&!tour?0:ms,done,wait);
}
function goto(i){abortTour();setStation(i)}
function toggleTour(){
  if(tour){abortTour();return}
  setTour(true);
  function orbit(i,delay){
    if(i===3){setTour(false);return}
    const length=Math.abs(state.a-i);
    setStation(i,length<.03?550:(i===0?2490:4010),()=>orbit(i+1,1930),delay);
  }
  orbit(0,0);
}
function keepBounds(a){
  const r=a.zoom;
  const dx=(a.zoom-1)*W*.457,dy=(a.zoom-1)*H*.424;
  a.dx=clamp(a.dx,-dx,dx);a.dy=clamp(a.dy,-dy,dy);
  return a;
}
function zoom(k,x=cx,y=cy,soft=false,from=state){
  abortTour();
  const q=clamp(from.zoom*k,1,10);
  const target=keepBounds({...from,zoom:q,dx:x-cx-(x-cx-from.dx)*q/from.zoom,dy:y-cy-(y-cy-from.dy)*q/from.zoom});
  if(soft&&!reduced)animate(target,291);
  else{Object.assign(state,target);update()}
}
function resize(){
  const bounds=$('stage').getBoundingClientRect();
  W=bounds.width;H=bounds.height;
  cx=W*.5;cy=H*(H<531?.454:W/H<.74?(H<725?.476:.438):.452);
  dpr=Math.min(devicePixelRatio||1,2.5,3900/Math.max(W,H));
  space=Math.min(H*(H<531?.54:W/H<.74?(H<690?.461:.512):.602),W*.902);
  for(let canvas of [$('night'),art,$('light')]){
    canvas.width=Math.round(W*dpr);canvas.height=Math.round(H*dpr);
  }
  keepBounds(state);update();
}
window.addEventListener('resize',resize);
$('tour').onclick=toggleTour;
$('sound').onclick=toggleSound;
$('more').onclick=()=>zoom(1.68,cx,cy,true);
$('less').onclick=()=>zoom(1/1.68,cx,cy,true);
$('home').onclick=()=>goto(Math.round(state.a));
$('full').hidden=!document.fullscreenEnabled;
$('full').onclick=async()=>{
  try{
    if(document.fullscreenElement)await document.exitFullscreen();else await document.documentElement.requestFullscreen();
  }catch(e){$('full').hidden=true}
};
document.addEventListener('fullscreenchange',()=>{
  $('full').setAttribute('aria-pressed',!!document.fullscreenElement);
  $('full').title=document.fullscreenElement?'退出全屏':'全屏';
  $('full').setAttribute('aria-label',$('full').title);resize();
});
$('sound').hidden=!(window.AudioContext||window.webkitAudioContext);


function glide(a){
  const j=Math.round(a);
  if(Math.abs(a-j)<.115)return j;
  return a;
}
function orbitEnd(){
  const a=glide(state.a);
  const tilt=Math.abs(state.tilt)<.174?0:state.tilt;
  if(tilt!==state.tilt||a!==state.a)animate({...state,a,tilt},reduced?0:472);
  update();
}
function span(){
  const [p,q]=Array.from(pointer.values());
  return {x:(p.x+q.x)/2,y:(p.y+q.y)/2,dist:Math.hypot(p.x-q.x,p.y-q.y)};
}
art.onpointerdown=e=>{
  if(!ready||e.button>0)return;
  abortTour();highlight(-1);hover=null;
  pointer.set(e.pointerId,{x:e.clientX,y:e.clientY});art.setPointerCapture(e.pointerId);
  if(pointer.size>1){drag=null;pinch={...span(),from:{...state}};return}
  const dir=state.a>1.975?-1:state.a<.025?1:0;
  drag={x:e.clientX,y:e.clientY,from:{...state},moved:false,dir,pan:state.zoom>1.2&&!e.shiftKey};
};
art.onpointermove=e=>{
  if(!ready)return;
  if(!pointer.has(e.pointerId)){
    if(e.pointerType==='mouse'){hover={x:e.clientX,y:e.clientY};highlight(pick(e.clientX,e.clientY,7))}
    return;
  }
  pointer.set(e.pointerId,{x:e.clientX,y:e.clientY});
  if(pointer.size>=2&&pinch){
    const q=span();
    zoom(q.dist/Math.max(pinch.dist,5),pinch.x,pinch.y,false,pinch.from);
    state.dx+=q.x-pinch.x;state.dy+=q.y-pinch.y;keepBounds(state);
    update();return;
  }
  if(!drag)return;
  const x=e.clientX-drag.x,y=e.clientY-drag.y,d=drag.from;
  if(!drag.moved&&Math.hypot(x,y)<4)return;
  drag.moved=true;art.style.cursor='grabbing';
  if(drag.pan){
    state.dx=d.dx+x;state.dy=d.dy+y;keepBounds(state);
  }else{
    const move=drag.dir!==0?drag.dir*Math.abs(x):x;
    state.a=clamp(d.a+move/Math.min(W*.58,H*.76),0,2);
    state.tilt=clamp(d.tilt-y/Math.min(W,H)*1.66,-1.44,1.44);
  }
  update();
};
art.onpointerleave=()=>{hover=null;highlight(-1)};
let lastTap=null;
function endDrag(e){
  if(!pointer.has(e.pointerId))return;
  pointer.delete(e.pointerId);
  if(pointer.size<2)pinch=null;
  if(drag&&pointer.size===0){
    const q=drag;drag=null;
    if(!q.moved&&e.type==='pointerup'){
      const x=e.clientX,y=e.clientY;
      if(lastTap&&performance.now()-lastTap.t<324&&Math.hypot(x-lastTap.x,y-lastTap.y)<28){
        goto(Math.round(state.a));lastTap=null;return;
      }
      const target=pick(x,y,e.pointerType==='mouse'?11:21);
      if(target>=0){open(film[target*10+9]);lastTap=null;return}
      lastTap={x,y,t:performance.now()};
    }else orbitEnd();
  }
  art.style.cursor='grab';update();
}
art.onpointerup=endDrag;
art.onpointercancel=endDrag;
art.onwheel=e=>{
  if(!ready)return;
  e.preventDefault();
  zoom(Math.exp(clamp(-e.deltaY*(e.deltaMode===1?.046:e.ctrlKey?.011:.0022),-.57,.57)),e.clientX,e.clientY);
};
let track=null;
const line=$('line');
function trackMove(e){
  const b=line.getBoundingClientRect();
  Object.assign(state,{a:clamp((e.clientX-b.x)*2/b.width,0,2),tilt:0,zoom:1,dx:0,dy:0});
  update();
}
line.onpointerdown=e=>{
  if(e.button>0)return;
  abortTour();
  const button=e.target.closest('[data-view]');
  track={start:e.clientX,button,moved:false};
  e.target.setPointerCapture(e.pointerId);
  if(!button)trackMove(e);
};
line.onpointermove=e=>{
  if(!track)return;
  if(Math.abs(e.clientX-track.start)>4)track.moved=true;
  if(!track.button||track.moved)trackMove(e);
};
line.onpointerup=()=>{
  if(!track)return;
  const {button,moved}=track;
  track=null;
  if(button&&!moved)goto(+button.dataset.view);
  else orbitEnd();
};
line.onpointercancel=()=>{track=null;orbitEnd()};
stops.forEach((b,i)=>b.onclick=e=>{if(e.detail===0)goto(i)});
window.addEventListener('keydown',e=>{
  if(e.altKey||e.metaKey||e.ctrlKey||!ready)return;
  if(dialog.open){
    if(e.key==='ArrowRight'||e.key==='ArrowLeft'){e.preventDefault();step(e.key==='ArrowRight'?1:-1)}
    if(e.key===' '&&!replay.hidden){e.preventDefault();if(!e.repeat)projectSecond()}
    if((e.key==='m'||e.key==='M')&&!printSound.hidden){e.preventDefault();if(!e.repeat)toggleSound()}
    return;
  }
  if((e.key===' '||e.key==='Enter')&&e.target.tagName==='BUTTON')return;
  const dest=motion?motion.target.a:state.a;
  switch(e.key){
    case 'ArrowRight':goto(Math.floor(dest+.0001)+1);break;
    case 'ArrowLeft':goto(Math.ceil(dest-.0001)-1);break;
    case '1':case '2':case '3':goto(+e.key-1);break;
    case ' ':toggleTour();break;
    case 'Home':goto(0);break;
    case 'End':goto(2);break;
    case 'Escape':case '0':goto(Math.round(state.a));break;
    case '=':case '+':case 'ArrowUp':zoom(1.69,cx,cy,true);break;
    case '-':case 'ArrowDown':zoom(1/1.69,cx,cy,true);break;
    case 'Enter':{
      if(!$('gift').hidden)open(349);
      else{let i=hot<0?pick(cx,cy,W):hot;open(i<0?348:film[i*10+9])}
      break;
    }
    case 'm':case 'M':toggleSound();break;
    default:return;
  }
  e.preventDefault();
});
let last=0,lastGlow=0;
function frame(t){
  if(!ready)return;
  requestAnimationFrame(frame);
  if(dialog.open||document.hidden)return;
  if(motion&&t>=motion.start){
    const m=motion;
    const q=m.ms?ease((t-m.start)/m.ms):1;
    for(const k in state)state[k]=mix(m.source[k],m.target[k],q);
    if(q>=1){
      Object.assign(state,m.target);motion=null;
      if(m.done)m.done();
    }
    update();
  }
  const dt=Math.min(.062,(t-last)*.001);last=t;
  if(dirty){
    cam=camera();project(cam);renderer(cam);dial(cam);marker(cam);
    $('less').disabled=state.zoom<1.01;
    $('more').disabled=state.zoom>9.97;
    if(hover)highlight(pick(hover.x,hover.y,7));
  }
  if(dirty||(!reduced&&t-lastGlow>42)){
    pulses=Math.max(0,pulses-dt*1.52);
    lighting(cam,reduced?0:t*.001);lastGlow=t;
  }
  dirty=false;
}
function boot(){
  resize();
  let gl=null;
  try{gl=art.getContext('webgl',{alpha:true,premultipliedAlpha:true,antialias:true,preserveDrawingBuffer:true})}catch(e){}
  if(gl){
    renderer=hardware(gl);
    art.addEventListener('webglcontextlost',e=>{e.preventDefault();ready=false});
    art.addEventListener('webglcontextrestored',()=>{renderer=hardware(gl);ready=true;update();requestAnimationFrame(frame)});
  }else renderer=canvasMode(art.getContext('2d'));
  ready=true;
  $('notice').hidden=true;
  requestAnimationFrame(frame);
}
const first=new Image();
first.onload=()=>{album.src=data.atlas};
album.onload=()=>{
  try{boot()}catch(e){$('notice').textContent='未能装片，请换用新版浏览器';console.error(e)}
};
album.onerror=()=>{$('notice').textContent='画卷不完整，请重新下载'};
first.onerror=album.onerror;
first.src=data.shots[348];
})();
