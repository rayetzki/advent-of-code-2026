import { getFileInput } from "../utils.mjs";
import { REGEX } from '../constants.js';

const maps = await getFileInput("input.txt");

const regions = maps.split(REGEX.DOUBLE_NEWLINE);

const DIRS = [[0, 1], [1, 0], [0, -1], [-1, 0]];

function manhattan(a, b) {
	return Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]);
}

function aStar(maze, start) {
	const goals = [];

	for (let row = 0; row < maze.length; row++) {
		for (let col = 0; col < maze[row].length; col++) {
			if (maze[row][col] === 'S') {
				goals.push([row, col]);
			}
		}
	}

	const heuristic = (pos) => Math.min(...goals.map(g => manhattan(pos, g)));

	const queue = [[start, 0, heuristic(start)]];
	const visited = new Set();
	const gScores = new Map();
	gScores.set(start.join(), 0);

	while (queue.length > 0) {
		queue.sort((a, b) => a[2] - b[2]);
		const [[x, y], dist] = queue.shift();

		const key = [x, y].join();
		if (visited.has(key)) continue;
		visited.add(key);

		if (maze[x][y] === 'S') {
			return dist;
		}

		for (const [dx, dy] of DIRS) {
			const [newX, newY] = [x + dx, y + dy];
			const cell = maze?.[newX]?.[newY];

			if (cell !== undefined && cell !== '#') {
				const newDist = dist + 1;
				const neighbourKey = [newX, newY].join();
		
				if (!gScores.has(neighbourKey) || newDist < gScores.get(neighbourKey)) {
					gScores.set(neighbourKey, newDist);
					const f = newDist + heuristic([newX, newY]);
					queue.push([[newX, newY], newDist, f]);
				}	
			}
		}
	}
}

function getMazeMinSteps(maze) {
	let minSteps = 0;

	for (let row = 0; row < maze.length; row++) {
		for (let col = 0; col < maze[0].length; col++) {
			if (maze[row][col] === '@') {
				minSteps += aStar(maze, [row, col]);				
			}
		}
	}

	return minSteps;
}

const part1 = regions
	.map((region) => getMazeMinSteps(region.split(REGEX.NEWLINE)))
	.reduce((acc, num) => acc * num, 1);

console.log('Part1:', part1);

function findBroadcastSteps(maze) {
	const starts = [];
	const goals = [];

	for (let row = 0; row < maze.length; row++) {
		for (let col = 0; col < maze[row].length; col++) {
			if (maze[row][col] === '@') {
				starts.push([row, col]);
			}
		
			if (maze[row][col] === 'S') {
				goals.push([row, col]);
			}
		}
	}

	function precomputeDistances() {
		const costs = new Map();
		const queue = [];

		for (const [gx, gy] of goals) {
			const key = [gx, gy].join();
			costs.set(key, 0);
			queue.push([[gx, gy], 0]);
		}

		while (queue.length > 0) {
			const [[x, y], dist] = queue.shift();

			for (const [dx, dy] of DIRS) {
				const [nx, ny] = [x + dx, y + dy];
				const cell = maze?.[nx]?.[ny];
				const key = [nx, ny].join();

				if (cell !== undefined && cell !== '#' && !costs.has(key)) {
					costs.set(key, dist + 1);
					queue.push([[nx, ny], dist + 1]);
				}
			}
		}

		return costs;
	}

	const costs = precomputeDistances();

	function moveRobot([x, y], [dx, dy]) {
		const newX = x + dx;
		const newY = y + dy;
		const cell = maze?.[newX]?.[newY];
		
		if (cell !== undefined && cell !== '#') {
			return [newX, newY];
		}
		
		return [x, y];
	}

	function heuristic(positions) {
		return Math.max(...positions.map(pos => costs.get(pos.join()) || 0));
	}

	const queue = [[starts, 0, heuristic(starts)]];
	const bestDistance = new Map();
	bestDistance.set(JSON.stringify(starts), 0);

	while (queue.length > 0) {
		queue.sort((a, b) => a[2] - b[2]);

		const [positions, steps] = queue.shift();
		const stateKey = JSON.stringify(positions);

		// Prune if we've found a better path to this state
		if (steps > (bestDistance.get(stateKey) || Infinity)) {
			continue;
		}

		if (positions.every(([x, y]) => maze[x][y] === 'S')) {
			return steps;
		}

		const newSteps = steps + 1;

		for (const dir of DIRS) {
			const newPositions = positions.map(pos => moveRobot(pos, dir));
			const newKey = JSON.stringify(newPositions);

			if (newSteps < (bestDistance.get(newKey) || Infinity)) {
				bestDistance.set(newKey, newSteps);
				const f = newSteps + heuristic(newPositions);
				queue.push([newPositions, newSteps, f]);
			}
		}
	}
}

const part2 = regions
	.map((region) => findBroadcastSteps(region.split(REGEX.NEWLINE)))
	.reduce((acc, num) => acc * num, 1);

console.log('Part2:', part2);