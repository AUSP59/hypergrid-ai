import http from 'k6/http';
import { check, sleep } from 'k6';
export const options = {
  vus: 10,
  duration: '30s',
  thresholds: { http_req_duration: ['p(95)<200'] },
};
export default function () {
  const url = 'http://localhost:8080/astar';
  const payload = JSON.stringify({start:[0,0],goal:[20,20],width:50,height:50});
  const params = { headers: { 'Content-Type': 'application/json' } };
  const res = http.post(url, payload, params);
  check(res, { 'status was 200': (r) => r.status === 200 });
  sleep(0.2);
}
