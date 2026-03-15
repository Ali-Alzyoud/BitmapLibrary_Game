import BitmapModule from './Bitmap.js';

const instance = await BitmapModule();
const paragraph = document.getElementById("status");
const canvasMap = document.getElementById("canvasMap");
const canvas = document.getElementById("canvas");


const { BitmapBuffer, Pixel, Renderer, BITMAP_RESIZE_OPTION, ImageFile } = instance;
let time;
let WorldInstance = new instance.World(22, 12);
let planeX = 0;
let planeY = 0.66;

let dirX =  -1;
let dirY = 0;
let angle = Math.PI;

// const response = await fetch('./sample_p6.ppm');
// const buffer = await response.arrayBuffer();
// const bytes = new Uint8Array(buffer);
// const ptr = instance._malloc(bytes.length);
// instance.HEAPU8.set(bytes, ptr);

// let bitmap = ImageFile.loadFromBytes(ptr, bytes.length);

// // bitmap = bitmap.resize(512, 512, BITMAP_RESIZE_OPTION.NEAREST_NEIGHBOR.value)
// const renderer = new Renderer(bitmap);
// renderer.setFillColor(Pixel.BLUE);     // red fill
// renderer.setStrokeColor(new Pixel(255, 255, 0));   // blue stroke
// renderer.setLineWidth(5);

let x1 = -1, y1 = -1;
canvas.addEventListener("mousemove", e => {
  // if(Date.now() - time < 200) return;
  const renderer = new Renderer(bitmap);
  renderer.setStrokeColor(Pixel.RED);
  renderer.setLineWidth(5);
  time = Date.now();
  const rect = canvas.getBoundingClientRect();
  const x2 = Math.floor((e.clientX - rect.left) / (rect.right - rect.left) * canvas.width);
  const y2 = Math.floor((e.clientY - rect.top) / (rect.bottom - rect.top) * canvas.height);

  if(x1 !== -1 && y1 !== -1){
    renderer.drawLine(x1, y1, x2, y2);
  }

  x1 = x2;
  y1 = y2;


  updateCanvas();
})

canvas.addEventListener("click", e => {
  const renderer = new Renderer(bitmap);
  renderer.setStrokeColor(new Pixel(
    Math.ceil(Math.random() * 255),
    Math.ceil(Math.random() * 255),
    Math.ceil(Math.random() * 255)));

  const rect = canvas.getBoundingClientRect();
  const x = Math.floor(e.clientX - rect.left);
  const y = Math.floor(e.clientY - rect.top);
  renderer.drawCircle(x, y, 40);
  updateCanvas();
})

canvas.addEventListener("dblclick", e => {
  const renderer = new Renderer(bitmap);
  const rect = canvas.getBoundingClientRect();
  const x = Math.floor(e.clientX - rect.left);
  const y = Math.floor(e.clientY - rect.top);
  renderer.fillBitmap(bitmap.resize(200, 200, BITMAP_RESIZE_OPTION.NEAREST_NEIGHBOR.value), x - 100, y - 100);
  updateCanvas();
})


function animate(angleIncrease) {
  // let Steps = 20;
  // let i = 0;
  // const interval = setInterval(() => {
  //   angle += angleIncrease/Steps;
  //   if(angle > 2 * Math.PI) {
  //     angle -= 2 * Math.PI;
  //   } else if(angle < 0) {
  //     angle += 2 * Math.PI;
  //   }
  //   i++;
  //   if(i > Steps) {
  //     i = 0;
  //     clearInterval(interval);
  //     return;
  //   }
  //   xCam = Math.cos(angle);
  //   yCam = Math.sin(angle);
  //   bitmap = instance.drawScene(xPlayer, yPlayer, xCam, yCam, planeX, planeY);
  //   updateCanvas();
  // }, 50);

  angle += angleIncrease;
  const newDirX = dirX * Math.cos(angleIncrease) - dirY * Math.sin(angleIncrease);
  const newDirY = dirX * Math.sin(angleIncrease) + dirY * Math.cos(angleIncrease);
  dirX = newDirX;
  dirY = newDirY;

  const newPlaneX =  planeX * Math.cos(angleIncrease) - planeY * Math.sin(angleIncrease);
  const newPlaneY =  planeX * Math.sin(angleIncrease) + planeY * Math.cos(angleIncrease);
  planeX = newPlaneX;
  planeY = newPlaneY;

  updateCanvas();
}

const keys = new Set();
window.addEventListener("keydown", (e) => {
  keys.add(e.code);
  e.preventDefault();
});
window.addEventListener("keyup",   (e) => {
  keys.delete(e.code);
  e.preventDefault();
});

setInterval(() => {
  if (keys.has("ArrowUp")) {
    // xPlayer += dirX;
    // yPlayer += dirY;
    WorldInstance.move(dirX, dirY, 0.5);
  } 
  if(keys.has("ArrowDown")) {
    // xPlayer -= dirX;
    // yPlayer -= dirY;
    WorldInstance.move(-dirX, -dirY, 0.5);
  }
  if (keys.has("ArrowLeft")) {
    animate(0.1);
    return;
  }
  if(keys.has("ArrowRight")) {
    animate(-0.1);
    return;
  }

  if(keys.has("KeyW")) {
    planeX += 0.1;
    // planeY += yCam * 0.1;
  }
  if(keys.has("KeyS")) {
    planeX -= 0.1;
    // planeY -= yCam * 0.1;
  }
  dirX = Math.cos(angle);
  dirY = Math.sin(angle);
  updateCanvas();
}, 100);

let rgba = null
function updateCanvas() {
  // const bitmap = instance.drawScene(xPlayer, yPlayer, xCam, yCam);
  let bitmap = WorldInstance.drawScene(dirX, dirY, planeX, planeY);
  const ptr = bitmap.getBuffer();
  rgba = new Uint8ClampedArray(ptr, bitmap.getWidth() * bitmap.getHeight() * 4);
  canvas.width = bitmap.getWidth();
  canvas.height = bitmap.getHeight();
  const ctx = canvas.getContext('2d');
  ctx.putImageData(new ImageData(rgba, bitmap.getWidth(), bitmap.getHeight()), 0, 0);


  let mapBitmap = WorldInstance.drawMap(dirX, dirY);
  mapBitmap.flipVertical();
  const mapPtr = mapBitmap.getBuffer();
  const mapRgba = new Uint8ClampedArray(mapPtr, mapBitmap.getWidth() * mapBitmap.getHeight() * 4);
  canvasMap.width = mapBitmap.getWidth();
  canvasMap.height = mapBitmap.getHeight();
  const ctxMap = canvasMap.getContext('2d');
  
  ctxMap.putImageData(new ImageData(mapRgba, mapBitmap.getWidth(), mapBitmap.getHeight()), 0, 0);


  paragraph.textContent = `Player: (${WorldInstance.getXPosition().toFixed(2)}, ${WorldInstance.getYPosition().toFixed(2)}) | Direction: (${dirX.toFixed(2)}, ${dirY.toFixed(2)}) | Angle: ${angle.toFixed(2)}`;
}

updateCanvas();
