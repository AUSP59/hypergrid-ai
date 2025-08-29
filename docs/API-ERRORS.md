# API Error Model

- `400` invalid payload (validated against JSON Schemas).
- `404` resource not found.
- `429` too many requests (rate limit).
- `500` internal error (request ID returned).
Response JSON: `{ "error": { "code": "string", "message": "string", "request_id": "uuid" } }`.
