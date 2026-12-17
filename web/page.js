// la page de clouds_view : la scène et le rendu viennent de l'adresse, Module configure Emscripten
const scenes = { simple: "one mountain", example: "a range", cervin: "the Matterhorn" };
const modes = { 0: "billboards", 60: "volumetric" };
const params = new URLSearchParams(location.search);
const scene = params.get("scene") in scenes ? params.get("scene") : "cervin";
const layers = Math.max(0, parseInt(params.get("layers"), 10) || 0);

// les liens gardent l'autre paramètre : changer de scène recharge la simulation
function links(element, choices, key, current) {
	for (const [value, label] of Object.entries(choices)) {
		const a = document.createElement("a");
		const next = new URLSearchParams(params);
		next.set(key, value);
		a.href = "?" + next;
		a.textContent = label;
		if (String(value) === String(current)) a.className = "current";
		if (element.childNodes.length) element.append(" · ");
		element.append(a);
	}
}
links(document.getElementById("scenes"), scenes, "scene", scene);
links(document.getElementById("modes"), modes, "layers", layers === 0 ? 0 : 60);

const panel = document.getElementById("panel");
const toggle = document.getElementById("toggle");
function fold(hidden) {
	panel.classList.toggle("hidden", hidden);
	toggle.textContent = hidden ? "show" : "hide";
}
toggle.onclick = () => fold(!panel.classList.contains("hidden"));
// sur un petit écran, le panneau commence replié : la scène d'abord
fold(matchMedia("(max-width: 600px)").matches);

const status = document.getElementById("status");
status.textContent = "Computing the wind over " + scenes[scene] + "…";
const canvas = document.getElementById("canvas");
canvas.addEventListener("contextmenu", (event) => event.preventDefault());

var Module = {
	canvas: canvas,
	arguments: ["-l", String(layers), scene + ".xml"],
	onSceneReady() { status.remove(); canvas.focus(); },
	print(text) { console.log(text); },
	printErr(text) { console.error(text); },
	onAbort(what) { status.textContent = "The simulation stopped: " + what; },
};
if (!document.createElement("canvas").getContext("webgl2"))
	status.textContent = "This browser has no WebGL 2.";
