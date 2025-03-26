document.addEventListener('DOMContentLoaded', () => {
    // DOM elements
    const todoList = document.getElementById('todo-list');
    const newTodoInput = document.getElementById('new-todo');
    const addButton = document.getElementById('add-button');

    // Load todos when page loads
    loadTodos();

    // Add event listener for adding new todos
    addButton.addEventListener('click', addTodo);
    newTodoInput.addEventListener('keypress', (e) => {
        if (e.key === 'Enter') {
            addTodo();
        }
    });

    // Function to load all todos from API
    function loadTodos() {
        fetch('/api/todos')
            .then(response => response.json())
            .then(todos => {
                todoList.innerHTML = '';
                todos.forEach(todo => {
                    appendTodoToDOM(todo);
                });
            })
            .catch(error => {
                console.error('Error loading todos:', error);
            });
    }

    // Function to add a new todo
    function addTodo() {
        const todoText = newTodoInput.value.trim();
        if (todoText === '') return;

        const payload = JSON.stringify({ title: todoText });

        fetch('/api/todos', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: payload
        })
        .then(response => {
            if (!response.ok) {
                throw new Error(`HTTP error: ${response.status}`);
            }
            return response.json();
        })
        .then(newTodo => {
            appendTodoToDOM(newTodo);
            newTodoInput.value = '';
        })
        .catch(error => {
            console.error('Error adding todo:', error);
        });
    }

    // Function to delete a todo
    function deleteTodo(id) {
        fetch(`/api/todos/${id}`, {
            method: 'DELETE'
        })
        .then(() => {
            const todoElement = document.getElementById(`todo-${id}`);
            if (todoElement) {
                todoElement.remove();
            }
        })
        .catch(error => {
            console.error('Error deleting todo:', error);
        });
    }

    // Function to toggle todo completion status
    function toggleTodoCompletion(id, isCompleted) {
        if (isCompleted) {
            // If checked, just delete the todo
            deleteTodo(id);
        } else {
            // If unchecked, just update the visual style
            const todoElement = document.getElementById(`todo-${id}`);
            const todoText = todoElement.querySelector('.todo-text');
            todoText.classList.add('completed');
        }
    }

    // Helper function to append a todo to the DOM
    function appendTodoToDOM(todo) {
        const todoItem = document.createElement('li');
        todoItem.className = 'todo-item';
        todoItem.id = `todo-${todo.id}`;

        const checkbox = document.createElement('input');
        checkbox.type = 'checkbox';
        checkbox.checked = false;
        checkbox.addEventListener('change', () => {
            toggleTodoCompletion(todo.id, checkbox.checked);
        });

        const todoText = document.createElement('span');
        todoText.className = 'todo-text';
        todoText.textContent = todo.title;

        const deleteButton = document.createElement('button');
        deleteButton.className = 'delete-btn';
        deleteButton.textContent = 'Delete';
        deleteButton.addEventListener('click', () => {
            deleteTodo(todo.id);
        });

        todoItem.appendChild(checkbox);
        todoItem.appendChild(todoText);
        todoItem.appendChild(deleteButton);

        todoList.appendChild(todoItem);
    }
});