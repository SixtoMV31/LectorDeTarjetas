from fastapi import FastAPI
from pydantic import BaseModel
import pymysql
app = FastAPI()

config={'host':'localhost',
        'user':'root',
        'password':'',
        'database':'registros'}
class AlumnoRequest(BaseModel):
    nombre:str
@app.get("/guardar")
def guardar_nombre(nombre:str):
    try:
        conection=pymysql.connect(**config)
        cursor=conection.cursor()
        #insertar el nombre
        sql="INSERT INTO alumnos (nombre) VALUES(%s)"
        cursor.execute(sql,(nombre,))

        conection.commit()
        alumno_id=cursor.lastrowid

        cursor.close()
        conection.close()
        return {"mensaje": "Guardado exitoso", "id":alumno_id, "nombre": nombre}

    except Exception as error:
        return {"error": str(error)}
@app.post("/guardar-alumnos")
def guardar_nombre(alumno:AlumnoRequest):
    try:
        conection=pymysql.connect(**config)
        cursor=conection.cursor()
        #insertar el nombre
        sql="INSERT INTO alumnos (nombre) VALUES(%s)"
        cursor.execute(sql,(alumno.nombre,))

        conection.commit()
        alumno_id=cursor.lastrowid

        cursor.close()
        conection.close()
        return {"mensaje": "Guardado exitoso", 
                "code": 200, 
                "data":{"id":alumno_id, "nombre": alumno.nombre}}

    except Exception as error:
        return {"mensaje": str(error), "code": 500, "data":{}}
@app.get("/")
def inicio():
    return {"message": "Api funcionando"}
