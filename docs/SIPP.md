# SIPP (Safe Interval Path Planning)

`hypergrid-sipp` plans in time using **safe intervals** per cell, given as JSON:
```json
{ "cells": [ { "q":0, "r":0, "intervals": [[0,5],[10,20]] }, ... ] }
```
Intervals are merged automatically. The search allows **wait** moves by default.
