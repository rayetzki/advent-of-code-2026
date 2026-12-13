import { CHARS, REGEX } from '../constants.js';
import { getFileInput } from '../utils.mjs';
import nerdamer from 'nerdamer';

const fileInput = await getFileInput('input.txt');

const rows = fileInput.split(REGEX.NEWLINE);

function parseRow(row) {
    const parts = row.split(REGEX.SPACE);
    
    if (row.includes('at')) {
        return {
            operator: 'at',
            fromPoint: parts.at(0),
            toPoint: parts.at(-1).split(CHARS.COMMA).map(Number)
        };
    } else if (row.includes('from')) {
        const offsetCoords = parts.at(-3).split(CHARS.COMMA).map(Number);

        return {
            operator: 'from',
            fromPoint:  parts.at(-1),
            toPoint: offsetCoords,
        }
    } else if (row.includes('between')) {
        return {
            operator: 'between',
            fromPoint: parts.at(-3),
            toPoint: parts.at(-1)
        };
    } else {
        throw new Error('Unknown operation: ', row);
    }
}

function getPointCoords(point) {
    const row = rows.find(row => row.startsWith(point + ' '));

    if (!row) throw new Error(`Unknown row for point: ${point}`);

    const { operator, fromPoint, toPoint } = parseRow(row);

    if (operator === 'at') {
        return toPoint;
    } else if (operator === 'from') {
        const [offsetX, offsetY] = toPoint;
        const [x, y] = getPointCoords(fromPoint);
        return [x + offsetX, y + offsetY];
    } else if (operator === 'between') {
        const [fromX, fromY] = getPointCoords(fromPoint);
        const [toX, toY] = getPointCoords(toPoint);
        return [(fromX + toX) / 2, (fromY + toY) / 2];
    }
}

console.log('Part 1:', getPointCoords('SHOVEL').join());

const equations = [];

for (const row of rows) {
    const parts = row.split(REGEX.SPACE);

     if (row.includes('at')) {
        const [X, Y] = parts.at(-1).split(CHARS.COMMA).map(Number);
        equations.push(`${parts[0]}x = ${X}`);
        equations.push(`${parts[0]}y = ${Y}`);
    } else if (row.includes('from')) {
        const [offsetX, offsetY] = parts.at(-3).split(CHARS.COMMA).map(Number);
        equations.push(`${parts[0]}x = ${parts.at(-1)}x + ${offsetX}`);
        equations.push(`${parts[0]}y = ${parts.at(-1)}y + ${offsetY}`);
    } else if (row.includes('between')) {
        equations.push(`${parts[0]}x = (${parts.at(-3)}x + ${parts.at(-1)}x) / 2`);
        equations.push(`${parts[0]}y = (${parts.at(-3)}y + ${parts.at(-1)}y) / 2`);
    }
}

const solutions = nerdamer.solveSystem(equations);

const coords = [solutions.elements[0].get('Xx').valueOf(), solutions.elements[0].get('Xy').valueOf()]

console.log('Part 2:', coords.join());