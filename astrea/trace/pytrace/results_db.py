"""Reading Trace results databases.

Every results table has a "run" column, so the runs of a Monte Carlo sweep share one database, and the "runs" table
records each run's swept parameters and configuration. Databases written before runs were recorded have neither, and
are read as a single run.
"""

import glob
import json
import os
import re
import sqlite3
from contextlib import closing

import pandas as pd


def find_database(path: str) -> str:
    """Return the results database at path, which is either the database itself or the directory that holds it."""
    if os.path.isfile(path):
        return path
    databases = sorted(glob.glob(os.path.join(path, "*.db")))
    if not databases:
        raise FileNotFoundError(f"No .db file found in {path}")
    if len(databases) > 1:
        print(f"Warning: several databases in {path}; using {databases[0]}")
    return databases[0]


def has_column(conn: sqlite3.Connection, table: str, column: str) -> bool:
    return any(row[1] == column for row in conn.execute(f"PRAGMA table_info({table})"))


def read_run(
    conn: sqlite3.Connection, table: str, run: int, columns: str = "*", where: str = ""
) -> pd.DataFrame:
    """Rows of one run from a results table, or an empty frame when the table does not exist."""
    clauses = [where] if where else []
    params: tuple = ()
    if has_column(conn, table, "run"):
        clauses.append("run = ?")
        params = (run,)
    query = f"SELECT {columns} FROM {table}"
    if clauses:
        query += " WHERE " + " AND ".join(clauses)
    try:
        return pd.read_sql_query(query, conn, params=params)
    except (pd.errors.DatabaseError, sqlite3.DatabaseError):
        return pd.DataFrame()


def read_all_runs(
    conn: sqlite3.Connection, table: str, columns: str, where: str = ""
) -> pd.DataFrame:
    """Rows of every run from a results table in one pass, with a run column (0 for a table without one)."""
    has_run = has_column(conn, table, "run")
    query = f"SELECT {'run, ' if has_run else ''}{columns} FROM {table}"
    if where:
        query += f" WHERE {where}"
    try:
        frame = pd.read_sql_query(query, conn)
    except (pd.errors.DatabaseError, sqlite3.DatabaseError):
        return pd.DataFrame()
    if not has_run:
        frame.insert(0, "run", 0)
    return frame


def list_runs(conn: sqlite3.Connection) -> list[tuple[int, dict]]:
    """Each run's index and swept parameters, in run order. A database without a runs table holds the single run 0."""
    try:
        rows = conn.execute("SELECT run, parameters FROM runs ORDER BY run").fetchall()
    except sqlite3.DatabaseError:
        return [(0, {})]
    return [(run, json.loads(parameters) if parameters else {}) for run, parameters in rows]


def run_label(parameters: dict) -> str:
    """Folder name for a run's plots, from its swept parameters, e.g. "constellation-altitude_km=550".

    Pairs are joined with "," in the order given, and characters that are unsafe in file names are replaced with "_".
    """
    text = ",".join(
        f"{chain}={value if isinstance(value, (int, float, str)) else json.dumps(value, separators=(',', ':'))}"
        for chain, value in parameters.items()
    )
    return re.sub(r"[^A-Za-z0-9._=,+-]", "_", text)


def default_plot_dir(db_path: str, run: int) -> str:
    """Plots go in a plots directory beside the database; a run of a sweep gets a subfolder named after its parameters."""
    plots = os.path.join(os.path.dirname(os.path.abspath(db_path)), "plots")
    with closing(sqlite3.connect(db_path)) as conn:
        parameters = dict(list_runs(conn)).get(run, {})
    return os.path.join(plots, run_label(parameters)) if parameters else plots
