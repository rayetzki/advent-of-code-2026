import { CHARS } from '../constants.js';
import { getFileInput } from '../utils.mjs';

const fileInput = await getFileInput('input.txt');
const routes = fileInput.split(CHARS.NEWLINE);

const graph = Object.create(null);

for (const route of routes) {
	const [from, to] = route.split(CHARS.DASH);
	const toList = to.split(CHARS.COMMA);

	graph[from] ??= [];
	
	for (const edge of toList) {
		graph[edge] ??= [];
		graph[edge].push(from);
		graph[from].push(edge);
	}
}

const costGraph = Object.create(null);

for (const [from, to] of Object.entries(graph)) {
	costGraph[from] = Object.create(null);
	costGraph[from][from] = 0;

	const queue = [{ node: from, dist: 0 }];

	while (queue.length > 0) {
		const { node: current, dist } = queue.shift();

		for (const next of graph[current]) {
			if (Object.hasOwn(costGraph[from], next)) {
				continue;
			}

			const nextDist = dist + 1;
			costGraph[from][next] = nextDist;
			queue.push({ node: next, dist: nextDist });
		} 
	}

	for (const start of to) {
		if (from !== start) {
			costGraph[from][start] = 1;
		}
		
		const queue = [...graph[start]];

		let currentCost = 1;

		while (queue.length > 0) {
			const current = queue.shift();

			if (Object.hasOwn(costGraph[from], current) || from === current) {
				continue;
			}

			currentCost++;
			queue.push(...graph[current]);
			costGraph[from][current] = currentCost;
		}
	}
}

let middleNode = null;
let bestTotal = Infinity;

for (const node of Object.keys(graph)) {
	let totalDist = 0;
	let maxDist = 0;

	for (const target of Object.keys(graph)) {
		const dist = costGraph[node][target] ?? Infinity;
		totalDist += dist;
		maxDist = Math.max(dist, maxDist);
	}

	if (totalDist < bestTotal || (totalDist === bestTotal && maxDist < bestMax)) {
		bestTotal = totalDist;
		bestMax = maxDist;
		middleNode = node;
	}
}

console.log('Part 1:', middleNode);