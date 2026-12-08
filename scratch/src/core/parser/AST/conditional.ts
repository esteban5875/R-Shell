import { AST_NODE, Actions, Ptr} from "./block.ts"

export class If extends AST_NODE {
    public Parent: Ptr;
    public Action: Actions;
    public Condition: Ptr;
    public executed: boolean = false; // set by the executor only: true once the executor evaluated this node
    public isTrue: boolean = false;   // set by the executor only: true when the condition was true

    constructor(action: Actions, condition: Ptr, parent: Ptr) {
        super();
        this.Parent = parent;
        this.Action = action;
        this.Condition = condition;
    }
}

export class Else extends AST_NODE {
    public Parent: Ptr;
    public Action: Actions;
    public executed: boolean = false; // set by the executor only: true once the executor visited this node
    public isTrue: boolean = false;   // set by the executor only: true when this else branch ran

    constructor(parent: Ptr, action: Actions) {
        super();
        this.Parent = parent;
        this.Action = action;
    }
}