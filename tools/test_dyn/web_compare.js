// Exact port of the compressor lines in note-kit/engines/strip-worklet.js (process(), useC branch)
const fs=require('fs');const fsr=48000;
const buf=fs.readFileSync('in.f32');const all=new Float32Array(buf.buffer,buf.byteOffset,buf.length/4);const N=all.length/2;
const L=all.subarray(0,N),R=all.subarray(N);
const lines=fs.readFileSync('gr_cpp.txt','utf8').split('\n');let p=0;let worst=0;
for(let k=0;k<7;k++){
  const [T,Rt,att,rel,K0]=lines[p++].split(' ').map(Number);
  const aA=Math.exp(-1/(fsr*Math.max(0.0001,att/1000))),aR=Math.exp(-1/(fsr*Math.max(0.005,rel/1000)));
  const Rr=Math.max(1,Rt),K=Math.max(0,K0);let gr=0,d=0,mx=0;
  for(let i=0;i<N;i++){
    const l=L[i],r=R[i];const x=20*Math.log10(Math.max(Math.abs(l),Math.abs(r))+1e-9),o=x-T;let tgt=0;
    if(2*o<-K)tgt=0;else if(2*Math.abs(o)<=K)tgt=(1/Rr-1)*Math.pow(o+K/2,2)/(2*K);else tgt=(1/Rr-1)*o;
    const c=tgt<gr?aA:aR;gr=tgt+(gr-tgt)*c;
    const cpp=parseFloat(lines[p+i]);d=Math.max(d,Math.abs(cpp+gr));mx=Math.max(mx,cpp);}
  p+=N;worst=Math.max(worst,d);
  console.log(`thr ${T} ratio ${Rt} att ${att} rel ${rel} knee ${K0}: max GR ${mx.toFixed(2)} dB, max |C++ − Web| = ${d.toExponential(2)} dB`);
}
console.log(worst<=0.1?'T3 OK (<= 0.1 dB)':'T3 FAIL',worst);
